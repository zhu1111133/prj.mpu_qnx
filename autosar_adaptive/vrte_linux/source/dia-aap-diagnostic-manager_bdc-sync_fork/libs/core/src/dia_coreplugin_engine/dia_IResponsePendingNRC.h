///*!
// * \file
// *
// * \brief      interface of IResponsePendingNRC
// *
// * \details    The interface-class covers method that indicates if response pending NRC is sent
// *
// * \component  Diagnostics
// *
// * \ingroup    dia_coreplugin_engine
// *
// * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
// */
//#ifndef __INCLUDED_DIA_INTERFACE_RESPONSE_PENDING_NRC__
//#define __INCLUDED_DIA_INTERFACE_RESPONSE_PENDING_NRC__
//
//
//#include <dia_core.h>
//#include <vector>
//
//
//
//namespace dia {
//namespace engine {
//
//constexpr IID IID_RESPONSE_PENDING_NRC                     =  0x4b6ff379U; // {28097478-4fec-43a0-b587-a9f847a2a865}
//
///// @brief IResponsePendingNRC class
///// @version IResponsePendingNRC_MAJOR_1
///// @version IResponsePendingNRC_MINOR_0
//class IResponsePendingNRC
//{
//public:
//
//   static IID getUID (void ) { return IID_RESPONSE_PENDING_NRC; }
//
//public:
//
//   //! To get the state if repsonsePending NRC is sent
//   virtual bool isResponsePendingNRCSent() const = 0;
//
//
//protected:
//   //! virtual base class destructor
//   virtual ~IResponsePendingNRC () {}
//};
//
//} // namespace engine
//} // namespace dia
//
//#endif /* __INCLUDED_DIA_INTERFACE_RESPONSE_PENDING_NRC__ */
