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
use snafu::{OptionExt, ResultExt};
use std::fs::File;
use std::io::{self, BufRead, BufReader};
use std::iter;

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
    pub fn missing_chunks(&self) -> Result<impl Iterator<Item = LineOrSkip>, Error> {
        let file = File::open(self.path.as_ref().context(NoPathForFile)?).context(Open)?;
        let lines: Result<Vec<String>, _> = BufReader::new(file).lines().collect();
        let lines = lines.context(Read)?;
        let mut marked_lines = vec![false; lines.len()];
        let mut unexecuted_lines = vec![false; lines.len()];
        let mut unexecuted_branches = vec![None; lines.len()];
        for line_number in self.unexecuted_lines() {
            let line_index = line_number - 1;
            catch! {
                *unexecuted_lines.get_mut(line_index)? = true;
            };
            for i in line_index.saturating_sub(1)..lines.len().min(line_index + 2) {
                catch! {
                    *marked_lines.get_mut(i)? = true;
                };
            }
        }
        for line in self.unexecuted_branches() {
            let line_index = line.line_number - 1;
            catch! {
                *unexecuted_branches.get_mut(line_index)? = Some((line.executed_branches, line.total_branches));
            };
            for i in line_index.saturating_sub(1)..lines.len().min(line_index + 2) {
                catch! {
                    *marked_lines.get_mut(i)? = true;
                };
            }
        }

        let mut is_unexecuted = true;
        let mut lines = lines
            .into_iter()
            .enumerate()
            .zip(marked_lines)
            .zip(unexecuted_lines)
            .zip(unexecuted_branches);
        Ok(iter::from_fn(move || {
            if !is_unexecuted {
                loop {
                    let ((((line_index, current), is_marked), line_is_unexecuted), branches) =
                        lines.next()?;
                    if is_marked {
                        is_unexecuted = true;
                        return Some(LineOrSkip::Line {
                            line_number: line_index + 1,
                            text: current,
                            is_unexecuted: line_is_unexecuted,
                            branches,
                        });
                    }
                }
            }

            let ((((line_index, current), is_marked), line_is_unexecuted), branches) =
                lines.next()?;

            if is_marked {
                Some(LineOrSkip::Line {
                    line_number: line_index + 1,
                    text: current,
                    is_unexecuted: line_is_unexecuted,
                    branches,
                })
            } else {
                is_unexecuted = false;
                Some(LineOrSkip::Skip)
            }
        }))
    }
}

pub enum LineOrSkip {
    Line {
        line_number: usize,
        text: String,
        is_unexecuted: bool,
        branches: Option<(usize, usize)>,
    },
    Skip,
}
