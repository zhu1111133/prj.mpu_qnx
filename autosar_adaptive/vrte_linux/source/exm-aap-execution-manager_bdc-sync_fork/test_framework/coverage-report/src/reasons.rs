//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

use crate::FileInfo;
use odds::vec::VecExt;
use snafu::{OptionExt, ResultExt};
use std::collections::HashMap;
use std::fs::File;
use std::io::{self, BufRead, BufReader};

#[derive(Default)]
pub struct ReasonsFinder {
    reasons: HashMap<usize, String>,
}

impl ReasonsFinder {
    pub fn lookup(&self, line_number: usize) -> Option<&str> {
        Some(&self.reasons.get(&line_number)?)
    }

    pub fn lookup_since(&self, line_number: usize, first_line_number: usize) -> Option<&str> {
        for line_number in (first_line_number..=line_number).rev() {
            if let Some(reason) = self.reasons.get(&line_number) {
                return Some(&reason);
            }
        }
        None
    }
}

#[derive(Debug, snafu::Snafu)]
pub enum Error {
    /// The file does not have a path.
    NoPathForFile,
    /// Could not open the file.
    Open { source: io::Error },
    /// Could not read the file.
    Read { source: io::Error },
}

impl FileInfo<'_> {
    pub fn find_reasons(&self) -> Result<ReasonsFinder, Error> {
        let file = File::open(self.path.as_ref().context(NoPathForFile)?).context(Open)?;
        let lines: Result<Vec<(usize, String)>, _> = BufReader::new(file)
            .lines()
            .enumerate()
            .map(|(line_index, line)| Ok((line_index + 1, line?)))
            .collect();
        let mut lines = lines.context(Read)?;

        lines.retain_mut(|(_, line)| {
            if let Some(line_comment) = line.split("//").skip(1).next() {
                let line_comment = line_comment.trim_start();

                // Case insensitive string starts with implementation
                let mut comment_chars = line_comment
                    .char_indices()
                    .flat_map(|(i, c)| c.to_lowercase().map(move |c| (i, c)));
                if "Not Covered:"
                    .chars()
                    .flat_map(char::to_lowercase)
                    .all(|c| comment_chars.next().map(|(_, c)| c) == Some(c))
                {
                    // Get the byte index of the rest of the string.
                    if let Some((i, _)) = comment_chars.next() {
                        // Cut out exactly the reason from here.
                        let index = line_comment[i..].trim_start().as_ptr() as usize
                            - line.as_ptr() as usize;
                        line.drain(..index);
                        line.drain(line.trim_end().len()..);
                    } else {
                        *line = String::new();
                    }
                    return true;
                }
            }
            false
        });

        Ok(ReasonsFinder {
            reasons: lines.into_iter().collect(),
        })
    }
}
