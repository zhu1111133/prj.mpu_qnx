/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_vrte_dmconfig
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_DMCONFIG_CONFIG_PARSER_VRTE_JSON_H_INCLUDED
#define DIA_VRTE_DMCONFIG_CONFIG_PARSER_VRTE_JSON_H_INCLUDED

#include <dia_ConfigurationParser.h>

namespace dia {

class ConfigParserVrteJson
   : public ukernel::ConfigurationParser
{
   friend class dia_ConfigParserVrteJson_UT;
public:
   //! C'tor
   ConfigParserVrteJson() = delete;

   ConfigParserVrteJson( std::string const& f_name, std::string const f_dmConfigFilepath );

   //! D'tor
   ~ConfigParserVrteJson() override = default;

   //! override parseConfiguration of the ConfigurationParser class
   tDiaResult parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_cfg_rup ) override;

   std::string getDMConfigFilePath() const
   {
      return m_dmConfigFilepath;
   }

private:

   //! Read DoIP configuration values from JSON file
   //!
   //! \param[in] f_flatbuffer_p -- Pointer to flatbuffer (parsed JSON)
   //!
   //! \return ConfigurationItem with all information stored inside
   std::unique_ptr<ukernel::ConfigurationItem> LoadDoIPConfiguration( const void* f_flatbuffer_p );

   //! Read UDS configuration values from JSON file
   //!
   //! \param[in] f_flatbuffer_p -- Pointer to flatbuffer (parsed JSON)
   //!
   //! \return ConfigurationItem with all information stored inside
   std::unique_ptr<ukernel::ConfigurationItem> LoadUdsConfiguration( const void* f_flatbuffer_p );

   //! Read uCore configuration values from JSON file
   //!
   //! \param[in] f_flatbuffer_p -- Pointer to flatbuffer (parsed JSON)
   //!
   //! \return ConfigurationItem with all information stored inside
   std::unique_ptr<ukernel::ConfigurationItem> LoadUCoreConfiguration( const void* f_flatbuffer_p );

   std::string m_dmConfigFilepath; //!< JSON filename of the configuration
};

} // namespace dia

#endif // DIA_VRTE_DMCONFIG_CONFIG_PARSER_VRTE_JSON_H_INCLUDED
