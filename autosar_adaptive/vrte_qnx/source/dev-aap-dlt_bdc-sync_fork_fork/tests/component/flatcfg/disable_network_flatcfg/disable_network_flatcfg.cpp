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

    DLT_REGISTER_APP("MODE", "LogChannel Mode lookup test");

    DLT_REGISTER_CONTEXT(ctx____, "NULLM", "LogChannel without mode");
    DLT_REGISTER_CONTEXT(ctx___c, "__CM", "LogChannel to Console only");
    DLT_REGISTER_CONTEXT(ctx__n_, "_N_M", "LogChannel to Network only");
    DLT_REGISTER_CONTEXT(ctx__nc, "N_CM", "LogChannel with n|c mode");
    DLT_REGISTER_CONTEXT(ctx_f__, "F__M", "LogChannel to File only");
    DLT_REGISTER_CONTEXT(ctx_f_c, "_FCM", "LogChannel with f|c mode");
    DLT_REGISTER_CONTEXT(ctx_fn_, "FN_M", "LogChannel with n|f mode");
    DLT_REGISTER_CONTEXT(ctx_fnc, "ALLM", "LogChannel with n|f|c mode");

    DLT_LOG(ctx____, DLT_LOG_WARN, DLT_UTF8("write to LogChannel without mode"));
    DLT_LOG(ctx___c, DLT_LOG_WARN, DLT_UTF8("write to LogChannel to Console only"));
    DLT_LOG(ctx__n_, DLT_LOG_WARN, DLT_UTF8("write to LogChannel to Network only"));
    DLT_LOG(ctx__nc, DLT_LOG_WARN, DLT_UTF8("write to LogChannel with n|c mode"));
    DLT_LOG(ctx_f__, DLT_LOG_WARN, DLT_UTF8("write to LogChannel to File only"));
    DLT_LOG(ctx_f_c, DLT_LOG_WARN, DLT_UTF8("write to LogChannel with f|c mode"));
    DLT_LOG(ctx_fn_, DLT_LOG_WARN, DLT_UTF8("write to LogChannel with n|f mode"));
    DLT_LOG(ctx_fnc, DLT_LOG_WARN, DLT_UTF8("write to LogChannel with n|f|c mode"));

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
