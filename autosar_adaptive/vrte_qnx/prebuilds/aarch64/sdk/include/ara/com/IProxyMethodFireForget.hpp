//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================


#ifndef COM_COM_IPROXYMETHODFIREFORGET_HPP
#define COM_COM_IPROXYMETHODFIREFORGET_HPP

namespace ara
{
namespace com
{
/**
 * @brief Template interface for F&F method binding on proxy side.
 *
 * The main purpose is the provision of a clean AUTOSAR conformant interface. Furthermore, it
 * enables the usage of different implementations on the transport path. It is supposed to be
 * a pure interface to allow variations in the particular implementation.
 */
template<typename... TArgs>
class IProxyMethodFireForget
{
protected:
    /** @brief Default constructor. */
    IProxyMethodFireForget() = default;

public:
    /** @brief Copy constructor not allowed. */
    IProxyMethodFireForget(const IProxyMethodFireForget&) = delete;

    /** @brief Move constructor not allowed. */
    IProxyMethodFireForget(IProxyMethodFireForget&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~IProxyMethodFireForget() = default;

    /** @brief Copy assignment operator not allowed. */
    IProxyMethodFireForget& operator=(const IProxyMethodFireForget&) = delete;

    /** @brief Move assignment operator not allowed. */
    IProxyMethodFireForget& operator=(IProxyMethodFireForget&&) = delete;

    /**
     * @brief Initialization function.
     *
     * Internal callback to prepare the object for usage.
     */
    virtual void init() = 0;

    /**
     * @brief Deinitialization function.
     *
     * Internal callback to prepare the object for destruction.
     */
    virtual void deinit() = 0;

    /**
     * \brief   The () operator is the main interface to the application for method calls. As described
     *          in the adaptive AUTOSAR specification, the method call should look like a conventional
     *          method call on application side.
     * \remark
     * @ID{[SWS_CM_EXT_90435_1]}
     */
    virtual void operator()(const TArgs... args) = 0;
};

} // namespace com
} // namespace ara

#endif // COM_COM_IPROXYMETHODFIREFORGET_HPP
