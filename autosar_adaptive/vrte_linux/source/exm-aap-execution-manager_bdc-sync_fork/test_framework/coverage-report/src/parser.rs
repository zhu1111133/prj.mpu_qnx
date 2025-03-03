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

#[derive(Debug, snafu::Snafu)]
pub enum Error {
    #[snafu(display("Error in line {}: {}", line_number, line))]
    Line {
        line_number: usize,
        line: String,
        source: LineError,
    },
}

#[derive(Debug, snafu::Snafu)]
pub enum LineError {
    /// Unknown kind of line.
    Kind,
    /// A file record was closed that was never started.
    UnexpectedEndOfFile,
    /// A new file record was started without the old one being closed.
    UnclosedFile,
    /// There is no file record that this line could refer to.
    NoFile,
    /// Failed to parse a source file line.
    SF { source: sf::Error },
    /// Failed to parse a function name line.
    FN { source: func_name::Error },
    /// Failed to parse a function name execution count line.
    FNDA { source: fnda::Error },
    /// Failed to parse a number of functions found line.
    FNF { source: fnf::Error },
    /// Failed to parse a number of functions hit line.
    FNH { source: fnh::Error },
    /// Failed to parse a branch execution count line.
    BRDA { source: brda::Error },
    /// Failed to parse a number of branches found line.
    BRF { source: brf::Error },
    /// Failed to parse a number of branches hit line.
    BRH { source: brh::Error },
    /// Failed to parse a line execution count line.
    DA { source: da::Error },
    /// Failed to parse a number of lines found line.
    LF { source: lf::Error },
    /// Failed to parse a number of lines hit line.
    LH { source: lh::Error },
}

pub fn parse(file: &str) -> Result<Vec<FileInfo<'_>>, Error> {
    let mut records = Vec::new();
    let mut record = None;
    for (line_number, line) in file.lines().enumerate() {
        let line = line.trim();
        parse_line(&mut records, &mut record, line).with_context(|| Line {
            line_number: line_number + 1,
            line: line.to_string(),
        })?;
    }
    Ok(records)
}

pub fn parse_line<'a>(
    records: &mut Vec<FileInfo<'a>>,
    record: &mut Option<FileInfo<'a>>,
    line: &'a str,
) -> Result<(), LineError> {
    if line == "end_of_record" {
        records.push(record.take().context(UnexpectedEndOfFile)?);
    } else {
        let mut splits = line.splitn(2, ':');
        let command = splits.next().context(Kind)?;
        let value = splits.next().context(Kind)?;

        if command == "TN" {
            let old_record = record.replace(FileInfo {
                record_name: value,
                ..Default::default()
            });
            if old_record.is_some() {
                return Err(LineError::UnclosedFile);
            }
            return Ok(());
        }

        let record = record.as_mut().context(NoFile)?;

        match command {
            "SF" => sf::parse(record, value).context(SF)?,
            "FN" => func_name::parse(record, value).context(FN)?,
            "FNDA" => fnda::parse(record, value).context(FNDA)?,
            "FNF" => fnf::parse(record, value).context(FNF)?,
            "FNH" => fnh::parse(record, value).context(FNH)?,
            "BRDA" => brda::parse(record, value).context(BRDA)?,
            "BRF" => brf::parse(record, value).context(BRF)?,
            "BRH" => brh::parse(record, value).context(BRH)?,
            "DA" => da::parse(record, value).context(DA)?,
            "LF" => lf::parse(record, value).context(LF)?,
            "LH" => lh::parse(record, value).context(LH)?,
            _ => return Err(LineError::Kind),
        }
    }

    Ok(())
}

pub mod sf {
    use super::FileInfo;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        #[snafu(display("The file record already had a path: {}", value))]
        OldPath { value: String },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let old_path = record.path.replace(value);
        if let Some(old_path) = old_path {
            return Err(Error::OldPath {
                value: old_path.to_string(),
            });
        }
        Ok(())
    }
}

pub mod func_name {
    use super::FileInfo;
    use snafu::{OptionExt, ResultExt};
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Expected the line number of the function.
        ExpectedLineNumber,
        /// Expected the name of the function.
        ExpectedName,
        /// Couldn't parse the line number of the function.
        ParseLineNumber { source: ParseIntError },
        #[snafu(display("There already was an old source line for the function: {}", value))]
        OldLineNumber { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let mut splits = value.split(',');
        let line_number = splits
            .next()
            .context(ExpectedLineNumber)?
            .parse()
            .context(ParseLineNumber)?;
        let name = splits.next().context(ExpectedName)?;
        let old_line_number = record
            .functions
            .entry(name)
            .or_default()
            .line_number
            .replace(line_number);
        if let Some(value) = old_line_number {
            return Err(Error::OldLineNumber { value });
        }
        Ok(())
    }
}

pub mod fnda {
    use super::FileInfo;
    use snafu::{OptionExt, ResultExt};
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Expected the execution count of the function.
        ExpectedExecutionCount,
        /// Expected the name of the function.
        ExpectedName,
        /// Couldn't parse the execution count of the function.
        ParseExecutionCount { source: ParseIntError },
        #[snafu(display("There already was an old execution count for the function: {}", value))]
        OldExecutionCount { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let mut splits = value.split(',');
        let execution_count = splits
            .next()
            .context(ExpectedExecutionCount)?
            .parse()
            .context(ParseExecutionCount)?;
        let name = splits.next().context(ExpectedName)?;
        let old_execution_count = record
            .functions
            .entry(name)
            .or_default()
            .execution_count
            .replace(execution_count);
        if let Some(value) = old_execution_count {
            return Err(Error::OldExecutionCount { value });
        }
        Ok(())
    }
}

pub mod fnf {
    use super::FileInfo;
    use snafu::ResultExt;
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Couldn't parse the number of functions found.
        Parse { source: ParseIntError },
        #[snafu(display("There already was an old number of functions found: {}", value))]
        Old { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let functions_found = value.parse().context(Parse)?;
        let old_functions_found = record.functions_found.replace(functions_found);
        if let Some(value) = old_functions_found {
            return Err(Error::Old { value });
        }
        Ok(())
    }
}

pub mod fnh {
    use super::FileInfo;
    use snafu::ResultExt;
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Couldn't parse the number of functions hit.
        Parse { source: ParseIntError },
        #[snafu(display("There already was an old number of functions hit: {}", value))]
        Old { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let functions_hit = value.parse().context(Parse)?;
        let old_functions_hit = record.functions_hit.replace(functions_hit);
        if let Some(value) = old_functions_hit {
            return Err(Error::Old { value });
        }
        Ok(())
    }
}

pub mod brda {
    use crate::{BranchInfo, FileInfo};
    use snafu::{OptionExt, ResultExt};
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Expected the line number of the branch.
        ExpectedLineNumber,
        /// Expected the block number of the branch.
        ExpectedBlockNumber,
        /// Expected the branch number of the branch.
        ExpectedBranchNumber,
        /// Expected the execution count of the branch.
        ExpectedExecutionCount,
        /// Couldn't parse the line number of the branch.
        ParseLineNumber { source: ParseIntError },
        /// Couldn't parse the block number of the branch.
        ParseBlockNumber { source: ParseIntError },
        /// Couldn't parse the branch number of the branch.
        ParseBranchNumber { source: ParseIntError },
        /// Couldn't parse the execution count of the branch.
        ParseExecutionCount { source: ParseIntError },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let mut splits = value.split(',');

        let line_number = splits
            .next()
            .context(ExpectedLineNumber)?
            .parse()
            .context(ParseLineNumber)?;

        let block_number = splits
            .next()
            .context(ExpectedBlockNumber)?
            .parse()
            .context(ParseBlockNumber)?;

        let branch_number = splits
            .next()
            .context(ExpectedBranchNumber)?
            .parse()
            .context(ParseBranchNumber)?;

        let execution_count = splits.next().context(ExpectedExecutionCount)?;

        let execution_count = if execution_count == "-" {
            0
        } else {
            execution_count.parse().context(ParseExecutionCount)?
        };

        record
            .branches
            .entry(line_number)
            .or_default()
            .push(BranchInfo {
                block_number,
                branch_number,
                execution_count,
            });

        Ok(())
    }
}

pub mod brf {
    use super::FileInfo;
    use snafu::ResultExt;
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Couldn't parse the number of branches found.
        Parse { source: ParseIntError },
        #[snafu(display("There already was an old number of branches found: {}", value))]
        Old { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let branches_found = value.parse().context(Parse)?;
        let old_branches_found = record.branches_found.replace(branches_found);
        if let Some(value) = old_branches_found {
            return Err(Error::Old { value });
        }
        Ok(())
    }
}

pub mod brh {
    use super::FileInfo;
    use snafu::ResultExt;
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Couldn't parse the number of branches hit.
        Parse { source: ParseIntError },
        #[snafu(display("There already was an old number of branches hit: {}", value))]
        Old { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let branches_hit = value.parse().context(Parse)?;
        let old_branches_hit = record.branches_hit.replace(branches_hit);
        if let Some(value) = old_branches_hit {
            return Err(Error::Old { value });
        }
        Ok(())
    }
}

pub mod da {
    use crate::{FileInfo, LineInfo};
    use snafu::{OptionExt, ResultExt};
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Expected the line number of the line.
        ExpectedLineNumber,
        /// Expected the execution count of the line.
        ExpectedExecutionCount,
        /// Couldn't parse the execution count of the line.
        ParseLineNumber { source: ParseIntError },
        /// Couldn't parse the execution count of the line.
        ParseExecutionCount { source: ParseIntError },
        #[snafu(display("There already was an old execution count for the line: {}", value))]
        OldExecutionCount { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let mut splits = value.split(',');

        let line_number = splits
            .next()
            .context(ExpectedLineNumber)?
            .parse()
            .context(ParseLineNumber)?;

        let execution_count = splits
            .next()
            .context(ExpectedExecutionCount)?
            .parse()
            .context(ParseExecutionCount)?;

        let old_line_info = record
            .lines
            .insert(line_number, LineInfo { execution_count });

        if let Some(old_line_info) = old_line_info {
            return Err(Error::OldExecutionCount {
                value: old_line_info.execution_count,
            });
        }
        Ok(())
    }
}

pub mod lf {
    use super::FileInfo;
    use snafu::ResultExt;
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Couldn't parse the number of lines found.
        Parse { source: ParseIntError },
        #[snafu(display("There already was an old number of lines found: {}", value))]
        Old { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let lines_found = value.parse().context(Parse)?;
        let old_lines_found = record.lines_found.replace(lines_found);
        if let Some(value) = old_lines_found {
            return Err(Error::Old { value });
        }
        Ok(())
    }
}

pub mod lh {
    use super::FileInfo;
    use snafu::ResultExt;
    use std::num::ParseIntError;

    #[derive(Debug, snafu::Snafu)]
    pub enum Error {
        /// Couldn't parse the number of lines hit.
        Parse { source: ParseIntError },
        #[snafu(display("There already was an old number of lines hit: {}", value))]
        Old { value: usize },
    }

    pub fn parse<'a>(record: &mut FileInfo<'a>, value: &'a str) -> Result<(), Error> {
        let lines_hit = value.parse().context(Parse)?;
        let old_lines_hit = record.lines_hit.replace(lines_hit);
        if let Some(value) = old_lines_hit {
            return Err(Error::Old { value });
        }
        Ok(())
    }
}
