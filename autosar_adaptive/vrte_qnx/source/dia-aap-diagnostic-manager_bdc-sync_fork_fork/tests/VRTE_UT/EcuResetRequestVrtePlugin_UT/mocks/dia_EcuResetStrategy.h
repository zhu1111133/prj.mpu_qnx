//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETSTRATEGY_H_INCLUDED
#define TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETSTRATEGY_H_INCLUDED

#include "dia_EcuReset.h"
#include <dia_core.h>

namespace dia {

namespace ukernel {

class Message;

} // namespace ukernel

namespace ecureset {

class EcuResetStrategy
   : public std::enable_shared_from_this<EcuResetStrategy>
{
public:
   //! class constructor
   EcuResetStrategy( const std::string& f_name, ResetType f_resetType )
      : mName( f_name ),
        mResetType( f_resetType )
   {
   }

   //! class destructor
   virtual ~EcuResetStrategy()
   {
   }

   //! get ECU reset type
   ResetType getResetType() const
   {
      return mResetType;
   }

protected:

   void setMessage( const std::shared_ptr<ukernel::Message>& f_message_sp )
   {
      m_message_sp = f_message_sp;
   }

protected:
   //! reset name
   std::string mName;
   //! unique reset identifier
   //! reset type
   ResetType mResetType;

   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };
};

} // namespace ecureset

} // namespace dia

#endif // TESTS_VRTE_UT_ECURESETREQUESTVRTEPLUGIN_UT_MOCKS_DIA_ECURESETSTRATEGY_H_INCLUDED
