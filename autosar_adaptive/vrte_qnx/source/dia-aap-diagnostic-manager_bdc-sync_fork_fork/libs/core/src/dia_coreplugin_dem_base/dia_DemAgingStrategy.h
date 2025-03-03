/*!
 * \file
 *
 * \brief      Aging Strategy Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_DEM_BASE_DIA_DEM_AGING_STRATEGY_H_INCLUDED
#define DIA_PLUGIN_DEM_BASE_DIA_DEM_AGING_STRATEGY_H_INCLUDED

// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {


class AgingStrategy
   : public ukernel::ObjectWithUID
{
public:
   //! constructor
   // RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   AgingStrategy( std::string const f_Name )
      : ukernel::Object(),
        ObjectWithUID( f_Name )
   {
   }

   ~AgingStrategy() override
   {
   }

//    //! fill the identified snapshot data records of the given event record with current data identifier information
//    //!
//    //! \param[] f_rEventRecord
//    //! \param[] f_pRecords
//    virtual tDiaResult collectSnapshotData( EventRecord& f_rEventRecord, std::list<std::shared_ptr<SnapshotDataRecord>>& f_pRecords ) = 0;

private:
   AgingStrategy() = delete;

   AgingStrategy( ObjectWithUID const& f_Obj ) = delete;

   AgingStrategy& operator=( ObjectWithUID const& f_Obj ) = delete;
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_BASE_DIA_DEM_AGING_STRATEGY_H_INCLUDED
