/*!
 * \file
 *
 * \brief      MeteringPoint
 *
 * \details    A dedicated point where some measurements shall
 *             be performed when metering is triggered.
 *             A metering point can be associated with several
 *             Measurements that we want to perform at metering
 *             points.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_DIA_METERINGPOINT_H_INCLUDED
#define DIA_UKERNEL_DIA_METERINGPOINT_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Measurement.h>
#include <dia_MeasurementTimes.h>
#include <dia_MeasurementCcr.h>
#include <dia_ProfilerTypes.h>

// C++ standard library headers
#include <vector>


namespace dia {

namespace ukernel {

class MeteringPoint
{
public:
   MeteringPoint() = delete;

   //! preferred constructor from performance point of view. No need to generate UID on-the-fly
   MeteringPoint( UID f_uid );

   //! preferred constructor from performance point of view. No need to generate UID on-the-fly
   MeteringPoint( UID f_uid, std::vector<uint8_t> const f_data );

   //! preferred constructor if UID is not predefined
   MeteringPoint( std::string const f_name );

   //! preferred constructor if UID is not predefined
   MeteringPoint( std::string const f_name, std::vector<uint8_t> const f_data );

   //! destructor
   virtual ~MeteringPoint();

   //! start the measurements assigned to this measurement point
   virtual void measure();

   void addMeasurement( UID const f_uid, std::unique_ptr<Measurement> f_measurement_up );

   void trace();

   bool getElapsedTime( MeteringPoint const& f_startMeteringPoint, ProfilerElapsedTime& f_elapsedTime );
   bool getCcrDiff( MeteringPoint const& f_startMeteringPoint, ProfilerCcrDiff& f_ccrDiff );

   uint32_t getSerialNumber() const
   {
      return m_serialNum;
   }

   virtual UID getUid() const
   {
      return m_uid;
   }

   virtual UID getBaseUid() const
   {
      return m_uid;
   }

   virtual UID getTypeUid() const
   {
      return METERPT_CLASSTYPE_BASE;
   }

   virtual std::string getMeteringPointName() const
   {
      return "N/A";
   }

   virtual const std::vector<uint8_t>& getAttachedData() const
   {
      return m_data;
   }

protected:
   MeasurementTimes const* getMeasurementTimes() const;
   virtual MeasurementCcr const* getMeasurementCcr() const;

   UID                                       m_uid;
   std::vector<std::unique_ptr<Measurement>> m_measurements;
   static uint32_t                           s_serial;
   uint32_t                                  m_serialNum;
   std::vector<uint8_t>                      m_data;
};


class MeteringPointGeneric
   : public MeteringPoint,
     public ObjectWithUID
{
public:
   MeteringPointGeneric() = delete;

   //! preferred constructor from performance point of view. No need to generate UID on-the-fly
   MeteringPointGeneric( UID f_uid, std::string f_name )
      : Object(),
        MeteringPoint( f_uid ),
        ObjectWithUID( f_name )
   {
   }

   //! preferred constructor from performance point of view. No need to generate UID on-the-fly
   MeteringPointGeneric( UID f_uid, std::string f_name, const std::vector<uint8_t>& f_data )
      : Object(),
        MeteringPoint( f_uid, f_data ),
        ObjectWithUID( f_name )
   {
   }

   //! preferred constructor if UID is not predefined
   //MeteringPointGeneric( const std::string& name );

   //! destructor
   ~MeteringPointGeneric() override
   {
   }

   UID getUid() const override
   {
      return ObjectWithUID::getUID();
   }

   UID getTypeUid() const override
   {
      return METERPT_CLASSTYPE_GENERIC;
   }

   std::string getMeteringPointName() const override
   {
      return getName();
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_DIA_METERINGPOINT_H_INCLUDED
