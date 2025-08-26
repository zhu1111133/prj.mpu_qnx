//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_ITESTERPRESENTLISTENER
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_ITESTERPRESENTLISTENER

#include <dia_core.h>
namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr dia::IID IID_TP_LISTENER = 0xba7c7348; // C32 of 63fcbec58e124f5aa93288250f0cd73b
class ITesterPresentListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_TP_LISTENER )
public:
   virtual ~ITesterPresentListener() = default;

   virtual void onTesterPresent() = 0;
};

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

} // dia

#endif /* LIBS_DIA_VRTEPLUGIN_DCM_DIA_ITESTERPRESENTLISTENER */
