// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_IDAEMON_H_
#define ARA_TSYNC_IDAEMON_H_

namespace ara {
namespace tsync {

class IDaemon {
   public:
    IDaemon() noexcept = default;
    virtual ~IDaemon() noexcept = default;
    IDaemon(const IDaemon&) = delete;
    IDaemon& operator=(const IDaemon&) = delete;
    virtual void Umask(void) /* noexcept */ = 0;
    virtual void ChDir(void) /* noexcept */ = 0;
    virtual void CloseStdStreams(void) /* noexcept */ = 0;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_IDAEMON_H_
