// Dump decompiled functions that reference selected strings, plus API callers.
// Config via environment so paths with spaces survive headless arg splitting:
//   DUMP_OUT      : output directory
//   DUMP_NEEDLES  : '||'-separated list of substrings to search for
//@category REA
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class DumpTargets extends GhidraScript {

    private DecompInterface ifc;
    private PrintWriter log;
    private Set<String> done = new HashSet<>();
    private int seq = 0;
    private String outDir;

    private String slug(String s) {
        StringBuilder b = new StringBuilder();
        for (char c : s.toCharArray()) {
            if (Character.isLetterOrDigit(c)) b.append(c);
            else b.append('_');
        }
        String r = b.toString();
        return r.length() > 40 ? r.substring(0, 40) : r;
    }

    private void dump(Function f, String reason) {
        if (f == null) return;
        String key = f.getEntryPoint().toString() + "|" + reason;
        if (!done.add(key)) return;
        try {
            DecompileResults res = ifc.decompileFunction(f, 180, monitor);
            String c = (res != null && res.decompileCompleted() && res.getDecompiledFunction() != null)
                    ? res.getDecompiledFunction().getC()
                    : "; decompilation failed: " + (res == null ? "null" : res.getErrorMessage());
            File out = new File(outDir, String.format("%03d_%s_%s.c", seq++, slug(reason), f.getName()));
            try (PrintWriter w = new PrintWriter(new OutputStreamWriter(new FileOutputStream(out), "UTF-8"))) {
                w.println("// function: " + f.getName() + " @ " + f.getEntryPoint());
                w.println("// reason: " + reason);
                w.println("// signature: " + f.getPrototypeString(false, false));
                w.println(c);
            }
            log.println("OK   " + out.getName());
        } catch (Exception e) {
            log.println("FAIL " + f.getName() + " " + reason + " : " + e);
        }
    }

    private void funcsReferencing(Address a, String reason) {
        for (Reference r : getReferencesTo(a)) {
            Function f = getFunctionContaining(r.getFromAddress());
            if (f != null) dump(f, reason);
        }
    }

    @Override
    public void run() throws Exception {
        outDir = System.getenv("DUMP_OUT");
        if (outDir == null) { println("DUMP_OUT not set"); return; }
        new File(outDir).mkdirs();
        log = new PrintWriter(new OutputStreamWriter(new FileOutputStream(new File(outDir, "dump_log.txt")), "UTF-8"), true);

        ifc = new DecompInterface();
        ifc.setOptions(new DecompileOptions());
        ifc.openProgram(currentProgram);

        FunctionManager fm = currentProgram.getFunctionManager();
        int nfunc = 0;
        try (PrintWriter inv = new PrintWriter(new OutputStreamWriter(
                new FileOutputStream(new File(outDir, "functions.txt")), "UTF-8"))) {
            for (Function f : fm.getFunctions(true)) {
                inv.println(f.getEntryPoint() + "\t" + f.getBody().getNumAddresses() + "\t" + f.getName());
                nfunc++;
            }
        }
        log.println("function count: " + nfunc);

        String spec = System.getenv("DUMP_NEEDLES");
        if (spec == null) spec = "smartctl||Health:||Performance:";
        Memory mem = currentProgram.getMemory();
        for (String needle : spec.split("\\|\\|")) {
            if (needle.isEmpty()) continue;
            byte[] pat = needle.getBytes("ISO-8859-1");
            List<Address> hits = new ArrayList<>();
            Address cur = mem.getMinAddress();
            while (cur != null) {
                Address found = mem.findBytes(cur, pat, null, true, monitor);
                if (found == null) break;
                hits.add(found);
                cur = found.add(1);
                if (hits.size() > 300) break;
            }
            log.println("needle '" + needle + "' -> " + hits.size() + " occurrence(s)");
            for (Address a : hits) {
                for (int d = -8; d <= 4; d++) {
                    Address probe = a.add(d);
                    if (probe != null && mem.contains(probe)) funcsReferencing(probe, needle);
                }
            }
        }

        // explicit functions by entry address: DUMP_FUNCS=0x..,0x..
        String fl = System.getenv("DUMP_FUNCS");
        if (fl != null && !fl.isEmpty()) {
            for (String a : fl.split(",")) {
                try {
                    Address ad = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(Long.decode(a.trim()));
                    Function f = getFunctionAt(ad);
                    if (f == null) f = getFunctionContaining(ad);
                    log.println("func " + a + " -> " + (f == null ? "NOT FOUND" : f.getEntryPoint().toString()));
                    dump(f, "func_" + a.trim());
                } catch (Exception e) {
                    log.println("func parse error " + a + ": " + e);
                }
            }
        }

        // functions referencing a data address: DUMP_XREF_TO=0x..,0x..
        String xl = System.getenv("DUMP_XREF_TO");
        if (xl != null && !xl.isEmpty()) {
            for (String a : xl.split(",")) {
                try {
                    Address ad = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(Long.decode(a.trim()));
                    int n = 0;
                    for (Reference r : getReferencesTo(ad)) {
                        n++;
                        Function f = getFunctionContaining(r.getFromAddress());
                        if (f != null) dump(f, "xref_" + a.trim());
                    }
                    log.println("xref " + a + " -> " + n + " reference(s)");
                } catch (Exception e) {
                    log.println("xref parse error " + a + ": " + e);
                }
            }
        }

        String[] apis = {"CreateProcessA", "CreateProcessW", "ShellExecuteA", "WinExec",
                         "DeviceIoControl", "GetProcAddress"};
        SymbolTable st = currentProgram.getSymbolTable();
        for (String api : apis) {
            SymbolIterator it = st.getSymbols(api);
            while (it.hasNext()) {
                Symbol s = it.next();
                for (Reference r : getReferencesTo(s.getAddress())) {
                    Function f = getFunctionContaining(r.getFromAddress());
                    if (f != null) dump(f, "api_" + api);
                }
            }
        }

        log.println("done. decompiled=" + seq);
        log.close();
        ifc.dispose();
    }
}
