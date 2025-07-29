//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READVINBYDID_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READVINBYDID_H_INCLUDED

#include <aradiagd_flatcfg_generated.h>
#include <string>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class ReadVinByDid
{
public:
   //! \brief Reads the vehicle identification number from application.
   //!
   //! \details This method forwards RDBI request to read vehicle identification request from application.
   //! \return  "00000000000000000" if the issue while reading VIN otherwise number returned from application.
   static std::string readDynamicVIN();

private:
   //! \brief Reads the pointer of didForVin container which holds the configuration of DID to read vehicle identification number.
   //!
   //! \details This method parse from the configuration root node and extracts the didForVin container.
   //! \return  Pointer to the didForVin container if successful otherwise nullptr.
   static const ARADIAGDFlatBuffer::ReadDataByIdentifier* didForVinConfigPtr();
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READVINBYDID_H_INCLUDED
