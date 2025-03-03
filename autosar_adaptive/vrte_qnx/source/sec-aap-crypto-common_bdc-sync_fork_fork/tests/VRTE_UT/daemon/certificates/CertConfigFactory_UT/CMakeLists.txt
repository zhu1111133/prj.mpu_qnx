#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# @copyright (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

add_crypto_ut(
  TARGET
  CertConfigFactory_UT

  SOURCES
  CertConfigFactory_UT.cpp
  ${DAEMON_DIR}/certificates/config/CertConfigFactory.cpp
  ${DAEMON_DIR}/certificates/config/flatcfg/EcuCfgCertManagerConfig.cpp
  ${DAEMON_DIR}/util/InputStream.cpp
  ${DAEMON_DIR}/util/OutputStream.cpp
  ${STUBS_DIR}/StubFlatCfgParser.cpp

  INCLUDES
  ${MOCKS_DIR}
  ${DAEMON_DIR}

  LIBS
  flatcfg-gen-crypto
)
