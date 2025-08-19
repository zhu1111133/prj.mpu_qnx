# @copyright 2024 ETAS GmbH. All rights reserved.

target_sources(rb-dm-rbdiag-diagnosticservices-vrte
    PRIVATE
        "AbstractServiceFactory.h"
        "AraComUdsServiceHandlerWrapper.cpp"
        "AraComUdsServiceHandlerWrapper.h"
        "AraComUdsServiceHandlerWrapperManager.cpp"
        "AraComUdsServiceHandlerWrapperManager.h"
        "DataElementProxy.cpp"
        "DataElementProxy.h"
        "DataIdentifierProxy.cpp"
        "DataIdentifierProxy.h"
        "DiagnosticservicesContextForNamespaces.cpp"
        "IDataIdentifierReader.h"
        "IUdsServiceHandlerWrapper.h"
        "IUdsServiceListener.h"
        "MetaInfoUtil.h"
        "MetaInfoUtil.cpp"
        "ServiceCreator.cpp"
        "ServiceCreator.h"
        "UdsServiceRequest.h"
        "VersionInfo_LibrbDmVrteRbdiagDiagnosticservices.cpp"
        "VersionInfo_LibrbDmVrteRbdiagDiagnosticservices.h"
)
