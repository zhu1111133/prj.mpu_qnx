/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_UDD_COMMUNICATION_PARAMETER__
#define __INCLUDED_DIA_UDD_COMMUNICATION_PARAMETER__

#include "udd.h"

namespace dia {

namespace udd {

////template <typename _T>
//class CommParam
//{
//public:
//    //! class constructor
//    CommParam ( uint32_t paramID, _T& pval )
//        : mID(paramID), mValue(pval)
//    {}
//
//    //! class destructor
//    virtual ~CommParam ( tVoid )
//    {}
//
//    //! return parameter value
//    _T& getValue ( tVoid ) const { return mValue; }
//
//protected:
//    //! unique parameter identifier
//    uint32_t mID;
//    //! parameter value
//    tVoid mValue;
//};
//
////! retrieve a 4byte property value
//static tDiaResult getProperty ( uint32_t propID, uint8_t& propValue );
////! retrieve a 4byte property value
//static tDiaResult getProperty ( uint32_t propID, uint32_t& propValue );
////! retrieve a byte stream property value
//static tDiaResult getProperty ( uint32_t propID, uint8_t propValue[], uint16_t propLength );

} // namespace udd

} // namespace dia
#endif /* __INCLUDED_DIA_UDD_COMMUNICATION_PARAMETER__ */
