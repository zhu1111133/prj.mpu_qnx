//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

use std::collections::BTreeMap;

macro_rules! catch {
    ($($code:tt)*) => {
        (|| { Some({ $($code)* }) })()
    }
}

pub mod chunks;
mod contiguous;
pub mod parser;
pub mod print_errors;
pub mod reasons;

pub use contiguous::Contiguous;

#[derive(Debug, Default)]
pub struct FileInfo<'f> {
    pub record_name: &'f str,
    pub path: Option<&'f str>,
    pub functions: BTreeMap<&'f str, FunctionInfo>,
    pub functions_found: Option<usize>,
    pub functions_hit: Option<usize>,
    pub branches: BTreeMap<usize, Vec<BranchInfo>>,
    pub branches_found: Option<usize>,
    pub branches_hit: Option<usize>,
    pub lines: BTreeMap<usize, LineInfo>,
    pub lines_found: Option<usize>,
    pub lines_hit: Option<usize>,
}

#[derive(Debug, Default)]
pub struct FunctionInfo {
    pub line_number: Option<usize>,
    pub execution_count: Option<usize>,
}

#[derive(Debug, Default)]
pub struct BranchInfo {
    pub block_number: usize,
    pub branch_number: usize,
    pub execution_count: usize,
}

#[derive(Debug, Default)]
pub struct LineInfo {
    pub execution_count: usize,
}

pub struct LineWithUnexecutedBranches {
    pub line_number: usize,
    pub executed_branches: usize,
    pub total_branches: usize,
}

impl<'a> FileInfo<'a> {
    pub fn unexecuted_functions(&self) -> impl Iterator<Item = (&'a str, &FunctionInfo)> + '_ {
        self.functions
            .iter()
            .filter(|(_, info)| info.execution_count.map_or(true, |c| c == 0))
            .map(|(name, info)| (*name, info))
    }

    pub fn unexecuted_lines(&self) -> impl Iterator<Item = usize> + '_ {
        self.lines
            .iter()
            .filter(|(_, info)| info.execution_count == 0)
            .map(|(line, _)| *line)
    }

    pub fn unexecuted_branches(&self) -> impl Iterator<Item = LineWithUnexecutedBranches> + '_ {
        self.branches
            .iter()
            .map(|(&line_number, info)| LineWithUnexecutedBranches {
                line_number,
                executed_branches: info.iter().filter(|b| b.execution_count > 0).count(),
                total_branches: info.len(),
            })
            .filter(|line| line.executed_branches < line.total_branches)
    }
}

fn common_prefix<'a>(paths: impl IntoIterator<Item = &'a str>) -> &'a str {
    let mut paths = paths.into_iter();
    if let Some(mut prefix) = paths.next() {
        for path in paths {
            let count = prefix
                .bytes()
                .zip(path.bytes())
                .take_while(|(a, b)| a == b)
                .count();
            prefix = &prefix[..count];
        }
        prefix
    } else {
        ""
    }
}

pub fn path_prefix<'a>(files: &[FileInfo<'a>]) -> &'a str {
    common_prefix(files.iter().filter_map(|f| f.path))
}
