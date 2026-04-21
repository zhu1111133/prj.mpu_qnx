// hpatch.h
// Created by sisong on 2019-12-30.
#ifndef hpatch_h
#define hpatch_h

    // return THPatchResult, 0 is ok
    //  'diffFileName' file is create by hdiffz app,or by create_compressed_diff(),create_compressed_diff_stream()
int hpatchz(const char *oldFileName,const char *diffFileName,
            const char *outNewFileName, long unsigned int cacheMemory);


#endif // hpatch_h
