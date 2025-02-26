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
 */
#ifndef LIBS_CORE_SRC_DIA_UKERNEL_DIA_METERINGPOINT_H_
#define LIBS_CORE_SRC_DIA_UKERNEL_DIA_METERINGPOINT_H_

#include <vector>

#include <dia_core.h>
#include <dia_Measurement.h>
#include <dia_MeasurementSysTime.h>
#include <dia_MeasurementCCR.h>
#include <dia_ProfilerTypes.h>

namespace dia {

namespace ukernel {

class MeteringPoint
{
public:
   MeteringPoint() = delete;

   //! preferred constructor from performance point of view. No need to generate UID on-the-fly
   MeteringPoint( UID uid );

   //! preferred constructor if UID is not predefined
   MeteringPoint( const std::string& name );

   //! destructor
   virtual ~MeteringPoint();

   //! start the measurements assigned to this measurement point
   virtual void evaluate();

   void addMeasurement( UID const uid, std::unique_ptr<Measurement> pMeasurement );

   void trace();

   bool getElapsedTime( MeteringPoint const& startMeteringPoint, ProfilerElapsedTime& f_ElapsedTime );
   bool getCCRdiff( MeteringPoint const& startMeteringPoint, ProfilerCCRdiff& f_CCRdiff );

   uint32_t getSerialNumber() const
   {
      return m_serialNum;
   }

   virtual UID getUID() const
   {
      return m_UID;
   }

   virtual UID getBaseUID() const
   {
      return m_UID;
   }

   virtual UID getTypeUid()
   {
      return METERPT_CLASSTYPE_BASE;
   }

   virtual std::string getMeteringPointName() const
   {
      return "N/A";
   }

protected:
   MeasurementSysTime const* getMeasurementSysTime() const;
   MeasurementCCR const* getMeasurementCCR() const;

   UID                                         m_UID;
   std::map<UID, std::unique_ptr<Measurement>> m_Measurements;
   static uint32_t                             m_serial;
   uint32_t                                    m_serialNum;
};


class MeteringPointGeneric
   : public MeteringPoint,
     public ObjectWithUID
{
public:
   MeteringPointGeneric() = delete;

   //! preferred constructor from performance point of view. No need to generate UID on-the-fly
   MeteringPointGeneric( UID uid, std::string name )
      : Object(),
        MeteringPoint( uid ),
        ObjectWithUID( name )
   {
   }

   //! preferred constructor if UID is not predefined
   //MeteringPointGeneric( const std::string& name );

   //! destructor
   ~MeteringPointGeneric() override
   {
   };

   UID getUID() const override
   {
      return ObjectWithUID::getUID();
   }

   UID getTypeUid() override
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

#endif /* LIBS_CORE_SRC_DIA_UKERNEL_DIA_METERINGPOINT_H_ */
