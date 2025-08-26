/*
 * dia_EngineConfigGen3g.h
 *
 *  Created on: 10.06.2013
 *      Author: stc2hi
 */

#ifndef DIA_ENGINECONFIG_H_
#define DIA_ENGINECONFIG_H_

#include <dia_core.h>
#include <dia_EngineServerConfiguration.h>


class dia_EngineConfig
   : public dia::engine::EngineServerConfiguration
{
public:
   //! class constructor
   dia_EngineConfig();

   //! class destructor
   virtual ~dia_EngineConfig();

   virtual dia::tDiaResult loadConfiguration();
   virtual dia::tDiaResult loadConfigurationInternal();

private:
   //! method to load Manufacturer and Supplier Check values from Configtree obtained after parsing ECUCFG
   dia::tDiaResult loadManufacturerSupplierConfiguration();

   //! method to load DiagCommonProp values from Configtree obtained after parsing ECUCFG
   void loadDiagCommonProperties();
};

#endif /* DIA_ENGINECONFIG_H_ */
