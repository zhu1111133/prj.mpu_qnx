/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_READER_HPP
#define FLATCFG_READER_HPP

#include "COMFlatBuffer/com_flatcfg_generated.h"
#include "ServiceDefinitionConfig.hpp"
#include "ara/log/logger.h"

namespace com
{
namespace someip
{
/**
 * @brief Class to configure a Manifest Front End.
 *
 * This class is used to retrieve the application configurations from the COM FlatCfg files
 * The configurations are readed and stored using the method prepareServiceInstances(). If this method returns true,
 * the stored data can be accesed using getServiceInstances().
 */
class FlatCfgReader
{
public:
    /**
     * @brief Constructor
     *
     */
    FlatCfgReader();

    /**
     * @brief Obtain application configuration from the flatbuffer file.
     *
     * Collects the configuration from the flatbuffer and stores it in a member variable.
     *
     * @return True if parsing of the flatbuffer data succeeded, false otherwise.
     */
    bool prepareServiceInstances();

    /**
     * @brief Returns the member variable, in which the configuration are stored.
     *
     * @return std::vector<ServiceDefinition> ServiceDefinitions.
     */
    std::vector<ServiceDefinition>& getServiceInstances();

private:
    /**
     * @brief Helper function to to collect COM data.
     *
     * @param comFb Pointer to the root COM node.
     */
    void collectConfig(const COMFlatBuffer::COMEcuCfg* comFb);

    /**
     * @brief Helper function to collect Events from a Provided or Required Service.
     *
     * @param events Pointer to the events structure.
     * @param serviceDefinition Provided or Required Service definition that should contain the events.
     */
    void collectEvents(const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment>>* events,
                       ServiceDefinition& serviceDefinition);

    /**
     * @brief Helper function to collect Methods from a Provided or Required Service.
     *
     * @param methods Pointer to the methods structure.
     * @param serviceDefinition Provided or Required Service definition that should contain the methods.
     */
    void collectMethods(const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment>>* methods,
                        ServiceDefinition& serviceDefinition);

    /**
     * @brief Helper function to collect Fields from a Provided or Required Service.
     *
     * @param fields Pointer to the methods structure.
     * @param serviceDefinition Provided or Required Service definition that should contain the fields.
     */
    void collectFields(const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment>>* fields,
                       ServiceDefinition& serviceDefinition);

    /**
     * @brief Helper function to collect ElementSecureComConfigs from a Provided or Required Service.
     *
     * It will use the partially configured ElementSecureComConfigs to create a full ElementSecureComConfig configuration.
     *
     * @param elementSecureComConfig Pointer to the ElementSecureComConfig structure.
     * @param serviceDefinition  Provided or Required Service definition that should contain the ElementSecureComConfigs.
     * @param elementSecureComConfigs Map that contains partially configured ElementSecureComConfigs.
     */
    void collectSecOCElementConfig(
        const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig>>*
            elementSecureComConfig,
        ServiceDefinition& serviceDefinition,
        const std::map<std::string, ElementSecOcConfig>& elementSecureComConfigs);

    /**
     * @brief Helper function to collect the partial ElementSecureComConfigs.
     *
     * @param cryptoKeySlotMapping Pointer to the ComSecOcToCryptoKeySlotMapping structure.
     * @param elementSecureComConfigs Map where to store the partially configured ElementSecureComConfigs.
     */
    void collectCryptoKeySlotMapping(
        const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping>>*
            cryptoKeySlotMapping,
        std::map<std::string, ElementSecOcConfig>& elementSecureComConfigs);

    /**
     * @brief Helper function to collect Instance SecOC Configs.
     *
     * @param instanceMappings Pointer to the SomeipServiceInstanceToMachineMapping structure.
     * @param serviceToIndex Map between the service ruleContextKey and its index in the ServiceDefinitions vector.
     */
    void collectSecOCInstanceConfig(
        const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping>>*
            instanceMappings,
        const std::map<std::string, size_t>& serviceToIndex);

    /**
     * @brief Helper function to collect SecOcSecureComProps.
     *
     * @param secureProps Pointer to the SecOcSecureComProps structure.
     * @param services Pointer to the ServiceInstanceRef structure.
     * @param serviceToIndex Map between the service ruleContextKey and its index in the ServiceDefinitions vector.
     * @param protocol The protocol of the SecOcSecureComProps.
     */
    void collectSecOcSecureComProps(
        const COMFlatBuffer::SecOcSecureComProps* secureProps,
        const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef>>* services,
        const std::map<std::string, size_t>& serviceToIndex,
        COMFlatBuffer::TransportLayerProtocolEnum protocol);

    /**
     * @brief Helper function to collect ISignal Mappings.
     *
     * @param iSignalMappings Pointer to the ServiceInstanceToSignalMapping structure.
     * @param triggeringToEvents Map between the ISignalTriggering ruleContextKey and the EventDefinition pointers.
     * @param serviceToIndex Map between the service ruleContextKey and its index in the ServiceDefinitions vector.
     */
    void collectISignalMappings(
        const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping>>* iSignalMappings,
        std::map<std::string, std::vector<EventDefinition*>>& triggeringToEvents,
        const std::map<std::string, size_t>& serviceToIndex);

    /**
     * @brief Helper function to collect Secured IPdu Configs.
     *
     * @param securedIPdus Pointer to the SecuredIPdu structure.
     * @param triggeringToEvents Map between the ISignalTriggering ruleContextKey and the EventDefinition pointers.
     */
    void collectSecuredIPdus(const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SecuredIPdu>>* securedIPdus,
                             const std::map<std::string, std::vector<EventDefinition*>>& triggeringToEvents);

    /** @brief List of service definitions. */
    std::vector<ServiceDefinition> serviceDefinitions_;

    /** @brief Logger. */
    ara::log::Logger& logger_;
};

} /* end namespace someip */
} /* end namespace com */

#endif /* FLATCFG_READER_HPP */
