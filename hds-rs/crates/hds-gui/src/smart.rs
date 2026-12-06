//! SMART attribute table.

use hds_view::model::{GuiAttribute, GuiDrive};
use rune::{col, el, row, text, El};

use crate::theme::{ty, Look};
use crate::widgets::{card, heading, pill};

/// Column widths; `None` takes the remaining space.
const COLUMNS: [(&str, Option<f32>); 8] = [
    ("ID", Some(44.0)),
    ("Attribute", None),
    ("Current", Some(68.0)),
    ("Worst", Some(60.0)),
    ("Threshold", Some(76.0)),
    ("Raw", Some(150.0)),
    ("Class", Some(104.0)),
    ("Status", Some(108.0)),
];

fn cell(width: Option<f32>, child: El) -> El {
    let c = row().items_center().child(child);
    match width {
        Some(w) => c.w(w),
        None => c.grow(1.0).shrink().min_w(120.0),
    }
}

pub fn view(l: &Look, d: &GuiDrive) -> El {
    let title = heading(
        l,
        "SMART attributes",
        Some(
            text(format!("{} attributes", d.attributes.len()))
                .font(ty::SMALL)
                .color(l.faint),
        ),
    );
    if d.attributes.is_empty() {
        return card(l).w_full().child(title).child(
            text("This drive returned no SMART attribute table (NVMe and SCSI drives report health through other pages, and an unprivileged read gets none).")
                .font(ty::SMALL)
                .color(l.faint)
                .wrap(),
        );
    }

    let mut header = row().w_full().px(12.0).py(8.0).gap(8.0);
    for (name, width) in COLUMNS {
        header = header.child(cell(
            width,
            text(name.to_uppercase()).font(ty::CAPS).color(l.faint),
        ));
    }

    let mut rows = col().w_full();
    for (i, a) in d.attributes.iter().enumerate() {
        rows = rows.child(attribute_row(l, i, a));
    }

    card(l)
        .w_full()
        .padding(0.0)
        .gap(0.0)
        .child(row().w_full().padding(16.0).child(title))
        .child(header.fill(l.track.alpha(0.6)))
        .child(rows)
}

fn attribute_row(l: &Look, i: usize, a: &GuiAttribute) -> El {
    let status = l.attribute(&a.status);
    let label = match a.status.as_str() {
        "ok" => "OK",
        "pre_fail" => "Pre-fail",
        "failing" => "Failing",
        _ => "Unknown",
    };
    let num = |v: u8| text(v.to_string()).font(ty::NUM).color(l.text);
    let name = row().gap(6.0).items_center().shrink().child(
        text(a.name.clone())
            .font(ty::BODY)
            .color(l.text)
            .shrink()
            .truncate(),
    );
    let name = if a.pre_failure {
        name.child(
            text("PF")
                .font(ty::CAPS)
                .color(l.warn)
                .help("Pre-failure attribute (SMART flag bit 0)"),
        )
    } else {
        name
    };
    let stripe = if i % 2 == 1 {
        l.track.alpha(0.35)
    } else {
        rune::Color::TRANSPARENT
    };
    row()
        .key(format!("smart/{}", a.id))
        .w_full()
        .px(12.0)
        .py(7.0)
        .gap(8.0)
        .items_center()
        .fill(stripe)
        .hover_fill(l.accent.alpha(0.08))
        .child(cell(
            COLUMNS[0].1,
            text(format!("{:>3}", a.id)).font(ty::NUM).color(l.muted),
        ))
        .child(cell(COLUMNS[1].1, name))
        .child(cell(COLUMNS[2].1, num(a.current)))
        .child(cell(COLUMNS[3].1, num(a.worst)))
        .child(cell(COLUMNS[4].1, num(a.threshold)))
        .child(cell(
            COLUMNS[5].1,
            col()
                .child(text(a.raw.to_string()).font(ty::NUM).color(l.text))
                .child(text(a.raw_hex.clone()).font(ty::MONO).color(l.faint)),
        ))
        .child(cell(
            COLUMNS[6].1,
            text(a.class.clone()).font(ty::SMALL).color(l.muted),
        ))
        .child(cell(COLUMNS[7].1, pill(l, label, status)))
        .child(el())
}
