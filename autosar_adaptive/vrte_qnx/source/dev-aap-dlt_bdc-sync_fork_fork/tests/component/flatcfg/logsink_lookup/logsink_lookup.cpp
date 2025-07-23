//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include <dlt/dlt.h>
#include <dlt/dlt_user_macros.h>

DLT_DECLARE_CONTEXT(ctx____)
DLT_DECLARE_CONTEXT(ctx___c)
DLT_DECLARE_CONTEXT(ctx__n_)
DLT_DECLARE_CONTEXT(ctx__nc)
DLT_DECLARE_CONTEXT(ctx_f__)
DLT_DECLARE_CONTEXT(ctx_f_c)
DLT_DECLARE_CONTEXT(ctx_fn_)
DLT_DECLARE_CONTEXT(ctx_fnc)

int main(int argc, char *argv[])
{
    (void) argc;
    (void) argv;

    DLT_REGISTER_APP("MODE", "LogSink Mode lookup test");

    DLT_REGISTER_CONTEXT(ctx____, "NULLM", "LogSink without mode");
    DLT_REGISTER_CONTEXT(ctx___c, "__CM", "LogSink to Console only");
    DLT_REGISTER_CONTEXT(ctx__n_, "_N_M", "LogSink to Network only");
    DLT_REGISTER_CONTEXT(ctx__nc, "N_CM", "LogSink with n|c mode");
    DLT_REGISTER_CONTEXT(ctx_f__, "F__M", "LogSink to File only");
    DLT_REGISTER_CONTEXT(ctx_f_c, "_FCM", "LogSink with f|c mode");
    DLT_REGISTER_CONTEXT(ctx_fn_, "FN_M", "LogSink with n|f mode");
    DLT_REGISTER_CONTEXT(ctx_fnc, "ALLM", "LogSink with n|f|c mode");

    DLT_LOG(ctx____, DLT_LOG_WARN, DLT_UTF8("write to LogSink without mode"));
    DLT_LOG(ctx___c, DLT_LOG_WARN, DLT_UTF8("write to LogSink to Console only"));
    DLT_LOG(ctx__n_, DLT_LOG_WARN, DLT_UTF8("write to LogSink to Network only"));
    DLT_LOG(ctx__nc, DLT_LOG_WARN, DLT_UTF8("write to LogSink with n|c mode"));
    DLT_LOG(ctx_f__, DLT_LOG_WARN, DLT_UTF8("write to LogSink to File only"));
    DLT_LOG(ctx_f_c, DLT_LOG_WARN, DLT_UTF8("write to LogSink with f|c mode"));
    DLT_LOG(ctx_fn_, DLT_LOG_WARN, DLT_UTF8("write to LogSink with n|f mode"));
    DLT_LOG(ctx_fnc, DLT_LOG_WARN, DLT_UTF8("write to LogSink with n|f|c mode"));

    DLT_UNREGISTER_CONTEXT(ctx____);
    DLT_UNREGISTER_CONTEXT(ctx___c);
    DLT_UNREGISTER_CONTEXT(ctx__n_);
    DLT_UNREGISTER_CONTEXT(ctx__nc);
    DLT_UNREGISTER_CONTEXT(ctx_f__);
    DLT_UNREGISTER_CONTEXT(ctx_f_c);
    DLT_UNREGISTER_CONTEXT(ctx_fn_);
    DLT_UNREGISTER_CONTEXT(ctx_fnc);

    DLT_UNREGISTER_APP_FLUSH_BUFFERED_LOGS();

    return 0;
}
