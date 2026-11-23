// Dump raw instructions for address ranges, plus function/thunk metadata and xrefs.
// Driven by env var DUMP_RANGES = "0xADDR:LEN||0xADDR:LEN"

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;

public class DumpRange extends GhidraScript {
    @Override
    public void run() throws Exception {
        String spec = System.getenv("DUMP_RANGES");
        if (spec == null || spec.isEmpty()) { println("no DUMP_RANGES"); return; }
        for (String part : spec.split("\\|\\|")) {
            if (part.trim().isEmpty()) continue;
            String[] bits = part.trim().split(":");
            long start = Long.parseLong(bits[0].replace("0x", ""), 16);
            int len = Integer.parseInt(bits[1]);
            Address a = toAddr(start);
            println("=== range " + bits[0] + " length " + len + " ===");
            Function f = getFunctionAt(a);
            if (f == null) {
                println("  (no function starts here)");
            } else {
                println("  function " + f.getName() + " entry=" + f.getEntryPoint()
                        + " body=" + f.getBody().getMinAddress() + ".." + f.getBody().getMaxAddress()
                        + " thunk=" + f.isThunk()
                        + " external=" + f.isExternal()
                        + " noreturn=" + f.hasNoReturn());
                if (f.isThunk()) println("  thunked function: " + f.getThunkedFunction(true));
            }
            Listing st = currentProgram.getListing();
            Instruction it = st.getInstructionAt(a);
            int n = 0;
            while (it != null && n < len) {
                println("  " + it.getAddress() + "  " + it.toString());
                it = it.getNext();
                n++;
            }
            if (it == null) println("  (no instruction at " + bits[0] + ", or listing ended)");
            ReferenceIterator ri = currentProgram.getReferenceManager().getReferencesTo(a);
            while (ri.hasNext()) {
                Reference r = ri.next();
                println("  xref from " + r.getFromAddress() + " type=" + r.getReferenceType());
            }
        }
    }
}
