//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// These may or may not get upstreamed to snafu at some point.

use std::error::Error;
use std::io::Write;
use termcolor::{BufferWriter, Color, ColorChoice, ColorSpec, WriteColor};

/// Iterates over the whole error chain.
pub fn chain<'a>(
    error: &'a (dyn Error + 'static),
) -> impl Iterator<Item = &'a (dyn Error + 'static)> {
    std::iter::successors(Some(error), |e| e.source())
}

/// Iterates over the sources of the error, skipping the error itself.
pub fn sources(error: &dyn Error) -> impl Iterator<Item = &(dyn Error + 'static)> {
    std::iter::successors(error.source(), |e| e.source())
}

pub trait PrintExt<T, E> {
    /// Prints the error if there is one.
    fn and_print_errors(self) -> Option<T>
    where
        E: Error;
}

impl<T, E> PrintExt<T, E> for Result<T, E> {
    /// Prints the error if there is one.
    fn and_print_errors(self) -> Option<T>
    where
        E: Error,
    {
        match self {
            Ok(t) => Some(t),
            Err(e) => {
                print_error(&e);
                None
            }
        }
    }
}

/// Print a whole chain of errors to stderr.
pub fn print_error(e: &dyn Error) {
    eprintln!();

    let bufwtr = BufferWriter::stderr(ColorChoice::Always);
    let mut buffer = bufwtr.buffer();
    let mut color = ColorSpec::new();
    color.set_fg(Some(Color::Red)).set_bold(true);

    buffer
        .set_color(&color)
        .expect("Error while printing error");
    write!(&mut buffer, "Error").expect("Error while printing error");

    buffer.reset().expect("Error while printing error");
    buffer
        .set_color(ColorSpec::new().set_bold(true))
        .expect("Error while printing error");
    writeln!(&mut buffer, ": {}", e).expect("Error while printing error");

    for source in sources(e) {
        buffer
            .set_color(&color)
            .expect("Error while printing error");
        write!(&mut buffer, "   Caused by").expect("Error while printing error");

        buffer.reset().expect("Error while printing error");
        writeln!(&mut buffer, " {}", source).expect("Error while printing error");
    }
    bufwtr.print(&buffer).expect("Error while printing error");
}
