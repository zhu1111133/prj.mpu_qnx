//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

use coverage_report::{
    chunks::LineOrSkip,
    parser::{self, parse},
    path_prefix,
    print_errors::{print_error, PrintExt},
    Contiguous, FileInfo,
};
use cpp_demangle::Symbol;
use pdf_canvas::{graphicsstate::Color, BuiltinFont, FontSource, Pdf};
use snafu::ResultExt;
use spsheet::{xlsx, Book, Cell, Sheet};
use std::{
    fs, io,
    path::{Path, PathBuf},
};
use syntect::{
    easy::HighlightLines,
    highlighting::{Color as SynColor, FontStyle, ThemeSet},
    parsing::SyntaxSet,
};

#[derive(Debug, snafu::Snafu)]
pub enum Error {
    /// Failed to locate the _coverage directory.
    CoverageDir,
    /// Failed to access the current working directory.
    NoWorkingDir { source: io::Error },
    #[snafu(display("Failed to read the info file at {}", path.display()))]
    Read { path: PathBuf, source: io::Error },
    /// Failed to parse the info file.
    Parse { source: parser::Error },
    /// Failed to write the spreadsheet.
    WriteXlsx { source: XlsxError },
    /// Failed to write the PDF.
    WritePdf { source: PdfError },
}

#[derive(Debug, snafu::Snafu)]
pub enum XlsxError {
    #[snafu(display("{:?}", error))]
    Xlsx { error: xlsx::XlsxError },
}

#[derive(Debug, snafu::Snafu)]
pub enum PdfError {
    /// Failed creating the PDF.
    Create { source: io::Error },
    /// Failed rendering a page.
    RenderPage { source: io::Error },
    /// Failed finishing the PDF.
    Finish { source: io::Error },
}

fn main() {
    try_run().and_print_errors();
}

fn try_run() -> Result<(), Error> {
    let mut path = find_info_file()?;

    let data = fs::read_to_string(&path).with_context(|| Read { path: path.clone() })?;
    let files = parse(&data).context(Parse)?;

    // Go back up to the _coverage folder.
    path.pop();
    path.pop();
    path.pop();

    let mut book = Book::new();
    book.add_sheet(build_functions_sheet(&files));
    book.add_sheet(build_lines_sheet(&files));
    book.add_sheet(build_branches_sheet(&files));

    path.push("report.xlsx");

    if let Err(error) = xlsx::write(&book, &path) {
        print_error(&Error::WriteXlsx {
            source: XlsxError::Xlsx { error },
        });
    }

    path.pop();
    path.push("report.pdf");

    build_pdf(&path, &files)
        .context(WritePdf)
        .and_print_errors();

    Ok(())
}

fn find_info_file() -> Result<PathBuf, Error> {
    let mut current_dir = std::env::current_dir().context(NoWorkingDir)?;
    loop {
        current_dir.push("_coverage");
        if current_dir.exists() {
            current_dir.push("qnx_vm_x86_64/_info_files/rb-exmd.info");
            return Ok(current_dir);
        }
        current_dir.pop();
        if !current_dir.pop() {
            return Err(Error::CoverageDir);
        }
    }
}

fn build_functions_sheet(files: &[FileInfo]) -> Sheet {
    let mut functions = Sheet::new("Functions");
    let prefix = path_prefix(files);

    let mut row = 1;
    functions.add_cell(Cell::str("Function Name", ""), 0, 0);
    functions.add_cell(Cell::str("File Path", ""), 0, 1);
    functions.add_cell(Cell::str("Line", ""), 0, 2);
    functions.add_cell(Cell::str("Reason", ""), 0, 3);

    for file in files {
        let reasons = file.find_reasons().unwrap_or_default();
        for (function, info) in file.unexecuted_functions() {
            let function_cell = if let Ok(symbol) = Symbol::new(function) {
                Cell::str(symbol.to_string(), String::from(""))
            } else {
                Cell::str(function, "")
            };
            functions.add_cell(function_cell, row, 0);
            if let Some(path) = file.path {
                functions.add_cell(Cell::str(&path[prefix.len()..], ""), row, 1);
            }
            if let Some(line_number) = info.line_number {
                functions.add_cell(Cell::float(line_number as _, ""), row, 2);
                if let Some(reason) =
                    reasons.lookup_since(line_number, line_number.saturating_sub(1))
                {
                    functions.add_cell(Cell::str(reason, ""), row, 3);
                }
            }
            row += 1;
        }
    }

    functions
}

fn build_lines_sheet(files: &[FileInfo]) -> Sheet {
    let mut functions = Sheet::new("Lines");
    let prefix = path_prefix(files);

    let mut row = 1;
    functions.add_cell(Cell::str("File Path", ""), 0, 0);
    functions.add_cell(Cell::str("Line", ""), 0, 1);
    functions.add_cell(Cell::str("Reason", ""), 0, 2);

    for file in files {
        let reasons = file.find_reasons().unwrap_or_default();
        let mut contiguous = Contiguous::default();
        for line_number in file.unexecuted_lines() {
            contiguous.new_line(line_number);

            if let Some(path) = file.path {
                functions.add_cell(Cell::str(&path[prefix.len()..], ""), row, 0);
            }
            functions.add_cell(Cell::float(line_number as _, ""), row, 1);
            if let Some(reason) = reasons.lookup_since(line_number, contiguous.since()) {
                functions.add_cell(Cell::str(reason, ""), row, 2);
            }
            row += 1;
        }
    }

    functions
}

fn build_branches_sheet(files: &[FileInfo]) -> Sheet {
    let mut functions = Sheet::new("Branches");
    let prefix = path_prefix(files);

    let mut row = 1;
    functions.add_cell(Cell::str("File Path", ""), 0, 0);
    functions.add_cell(Cell::str("Line", ""), 0, 1);
    functions.add_cell(Cell::str("Executed Branches", ""), 0, 2);
    functions.add_cell(Cell::str("Total Branches", ""), 0, 3);
    functions.add_cell(Cell::str("Reason", ""), 0, 4);

    for file in files {
        let reasons = file.find_reasons().unwrap_or_default();
        let mut contiguous = Contiguous::default();
        for line in file.unexecuted_branches() {
            if let Some(path) = file.path {
                functions.add_cell(Cell::str(&path[prefix.len()..], ""), row, 0);
            }
            functions.add_cell(Cell::float(line.line_number as _, ""), row, 1);
            functions.add_cell(Cell::float(line.executed_branches as _, ""), row, 2);
            functions.add_cell(Cell::float(line.total_branches as _, ""), row, 3);
            contiguous.new_line(line.line_number);
            if let Some(reason) = reasons.lookup_since(line.line_number, contiguous.since()) {
                functions.add_cell(Cell::str(reason, ""), row, 4);
            }
            row += 1;
        }
    }

    functions
}

fn build_pdf(path: &Path, files: &[FileInfo]) -> Result<(), PdfError> {
    let ss = SyntaxSet::load_defaults_nonewlines();
    let ts = ThemeSet::load_defaults();
    let theme = &ts.themes["InspiredGitHub"];
    let syntax = ss
        .find_syntax_by_extension("cpp")
        .expect("Can't find the syntax highlighter for C++");

    let prefix = path_prefix(files);
    let mut pdf = Pdf::create(&path.to_string_lossy()).context(Create)?;

    pdf.set_title("Missing Coverage Lines");

    for file in files {
        let mut height = 20.0 + 3.0 * 8.0;
        let mut found_line = false;
        for line in file.missing_chunks().into_iter().flatten() {
            match line {
                LineOrSkip::Line { .. } => {
                    found_line = true;
                    height += 8.0;
                }
                LineOrSkip::Skip => {
                    height += 16.0;
                }
            }
        }
        if !found_line {
            continue;
        }

        pdf.render_page(700.0, height, |canvas| {
            let font = BuiltinFont::Courier;
            let font_bold = BuiltinFont::Courier_Bold;

            let mut y = height - 20.0;
            let start_x = 16.0;
            let em_width = font.get_width(8.0, "M");

            if let Some(path) = file.path {
                let path = Path::new(path);
                let path = path.strip_prefix(prefix).unwrap_or(path).to_string_lossy();
                canvas.add_outline(&path);
                canvas.set_fill_color(Color::rgb(200, 100, 50))?;
                canvas.left_text(start_x, y, font_bold, 8.0, &path)?;
                canvas.set_fill_color(Color::rgb(0, 0, 0))?;
                y -= 16.0;
            }

            let orig_y = y;

            let branches_x = start_x;
            let line_number_x = branches_x + 38.0;
            let ellipsis_x = line_number_x - 2.3;
            let pane_left_x = line_number_x + 4.0;

            let ascender = 3.0;

            let pane_right_x = 700.0 - start_x;
            let pane_width = pane_right_x - pane_left_x;

            let mut contiguous = Contiguous::default();
            let reasons = file.find_reasons().unwrap_or_default();

            for line in file.missing_chunks().into_iter().flatten() {
                match line {
                    LineOrSkip::Line {
                        is_unexecuted,
                        branches,
                        line_number,
                        ..
                    } => {
                        contiguous.new_line(line_number);
                        if is_unexecuted || branches.is_some() {
                            if reasons
                                .lookup_since(line_number, contiguous.since())
                                .is_some()
                            {
                                canvas.set_fill_color(Color::rgb(240, 255, 210))?;
                            } else if branches.map_or(false, |(executed, _)| executed > 0) {
                                canvas.set_fill_color(Color::rgb(255, 240, 210))?;
                            } else {
                                canvas.set_fill_color(Color::rgb(255, 225, 225))?;
                            }
                        } else {
                            canvas.set_fill_color(Color::rgb(245, 245, 245))?;
                            contiguous = Contiguous::default();
                        }
                        canvas.rectangle(pane_left_x, y - ascender, pane_width, 9.0)?;
                        canvas.fill()?;
                        y -= 8.0;
                    }
                    LineOrSkip::Skip => {
                        y -= 16.0;
                        contiguous = Contiguous::default();
                    }
                }
            }

            y = orig_y;

            let mut highlighter = HighlightLines::new(syntax, theme);

            contiguous = Contiguous::default();

            for line in file.missing_chunks().into_iter().flatten() {
                match line {
                    LineOrSkip::Line {
                        line_number,
                        text,
                        branches,
                        is_unexecuted,
                    } => {
                        contiguous.new_line(line_number);
                        if let Some((executed, total)) = branches {
                            if reasons
                                .lookup_since(line_number, contiguous.since())
                                .is_some()
                            {
                                canvas.set_fill_color(Color::rgb(80, 200, 80))?;
                            } else if executed > 0 {
                                canvas.set_fill_color(Color::rgb(200, 150, 60))?;
                            } else {
                                canvas.set_fill_color(Color::rgb(200, 80, 80))?;
                            }
                            let text = format!("{}/{}", executed, total);
                            canvas.rectangle(
                                start_x - 2.0,
                                y - ascender,
                                em_width * text.len() as f32 + 2.0 * 2.0,
                                8.0 + 2.0,
                            )?;
                            canvas.fill()?;
                            canvas.set_fill_color(Color::rgb(255, 255, 255))?;
                            canvas.left_text(start_x, y, font_bold, 8.0, &text)?;
                        }
                        if !(is_unexecuted || branches.is_some()) {
                            contiguous = Contiguous::default();
                        }

                        canvas.set_fill_color(Color::rgb(150, 150, 150))?;
                        canvas.right_text(line_number_x, y, font, 8.0, &line_number.to_string())?;

                        canvas.set_fill_color(Color::rgb(0, 0, 0))?;

                        let highlights = highlighter.highlight(&text, &ss);
                        let mut x = pane_left_x;
                        for (style, text) in highlights {
                            let SynColor { r, g, b, .. } = style.foreground;
                            canvas.set_fill_color(Color::rgb(r, g, b))?;
                            let font = if style.font_style.contains(FontStyle::BOLD) {
                                font_bold
                            } else {
                                font
                            };
                            let end_x = x + em_width * text.len() as f32;
                            if end_x >= pane_right_x {
                                break;
                            }
                            canvas.left_text(x, y, font, 8.0, text)?;
                            x = end_x;
                        }

                        y -= 8.0;
                    }
                    LineOrSkip::Skip => {
                        canvas.set_fill_color(Color::rgb(150, 150, 150))?;
                        canvas.circle(ellipsis_x, y + 0.5, 0.7)?;
                        canvas.fill()?;
                        canvas.circle(ellipsis_x, y - 2.5, 0.7)?;
                        canvas.fill()?;
                        canvas.circle(ellipsis_x, y - 5.5, 0.7)?;
                        canvas.fill()?;
                        y -= 16.0;
                        highlighter = HighlightLines::new(syntax, theme);
                        contiguous = Contiguous::default();
                    }
                }
            }

            Ok(())
        })
        .context(RenderPage)?;
    }

    pdf.finish().context(Finish)?;

    Ok(())
}
