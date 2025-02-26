/*!
 * \file     dia_ITesterPresentListener.h
 *
 * \brief    ITesterPresentListener  class header
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup dia_vrte_dcm
 *
 * \copyright (c) 2023 ETAS GmbH. All rights reserved.
 */

#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_ITESTERPRESENTLISTENER
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_ITESTERPRESENTLISTENER
#include <dia_core.h>
namespace dia {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr dia::IID IID_TP_LISTENER = 0xba7c7348; // C32 of 63fcbec58e124f5aa93288250f0cd73b
class ITesterPresentListener: public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID(IID_TP_LISTENER)
   public:
   virtual ~ITesterPresentListener() = default;
   virtual void onTesterPresent() = 0;   
};

}
#endif /* LIBS_DIA_VRTEPLUGIN_DCM_DIA_ITESTERPRESENTLISTENER */
