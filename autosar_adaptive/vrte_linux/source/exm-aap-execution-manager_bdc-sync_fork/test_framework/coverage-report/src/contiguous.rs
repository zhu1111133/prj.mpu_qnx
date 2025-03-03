//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#[derive(Default)]
pub struct Contiguous {
    since: usize,
    last: usize,
}

impl Contiguous {
    pub fn new_line(&mut self, line_number: usize) {
        if line_number != self.last + 1 {
            self.since = line_number.saturating_sub(1);
        }
        self.last = line_number;
    }

    pub fn since(&self) -> usize {
        self.since
    }
}
