set(PROXIES
    "com/testing/bm/testbmevent"
    "com/testing/bm/testbmmethod")

set(SKELETONS
    "com/testing/bm/testbmevent"
    "com/testing/bm/testbmmethod")

set(ARXML_FILES
    "BM_IPC.arxml")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")

setup_binary_test_gen()
