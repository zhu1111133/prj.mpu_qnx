add_crypto_ut(
    TARGET
    DeploymentManager_UT
  
    SOURCES
    DeploymentManager_UT.cpp
    ${STUBS_DIR}/StubConfigFactoryEcucfg.hpp
    ${DAEMON_DIR}/ksp/DeploymentManager.cpp
    ${STUBS_DIR}/StubDeploymentConfig.cpp

    INCLUDES
    ${DAEMON_DIR}
    ${MOCKS_DIR}
    ${STUBS_DIR}
  )
