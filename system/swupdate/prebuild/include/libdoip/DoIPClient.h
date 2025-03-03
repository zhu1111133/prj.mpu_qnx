#ifndef DOIP_CLIENT_H
#define DOIP_CLIENT_H

#include <stdint.h>

#define UDS_PAYLOAD_LENGTH                      60U

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DoIPDiagMessage {
    uint32_t payloadLength;
    uint8_t payload[UDS_PAYLOAD_LENGTH];
} DoIPDiagMessage;

/**
 *
 * \brief Start DoIP Stack Client System.
 *
 * A UDS application must call this function once before establishing connection between 
 * server or make any operations on DoIP.
 * 
 * \return 0, if it is executed successfully, and 1 for otherwise
 */
uint32_t DoIP_InitClient();

/**
 *
 * \brief Exit DoIP Stack Client System.
 *
 * A UDS application must call this function after finishing all DoIP operations and release
 * all allocated resources and connections.
 * 
 */
void DoIP_DeinitClient();

/**
 *
 * \brief Create a DoIP Client entity to start the communication.
 *
 * An UDS application must call this function to create a DoIP Client entity for preallocating
 * resources and configuring paramters after DoIP System initialization. The entity state would
 * be transmitted from UNUSED to ALLOCATED. After creation, the user could configure other DoIP
 * parameters (e.g. protocol version) in ALLOCATED state, and finally start this connection.
 * 
 * \return 0, if it is executed successfully, and 1 for otherwise
 * 
 * \param _entityIdAddr Pointer to save the DoIP Client Entity ID if created successfully
 * \param _destIpAddr Provide the destination IP Address to connect
 * \param _destPort Provide the destination TCP port to connect
 * \param _clientLogicalAddr Set the client (local) logical address for DoIP connection
 * \param _serverLogicalAddr Set the server (remote) logical address for DoIP connection
 */
uint32_t DoIP_CreateClient(uint16_t *_entityIdAddr, const char *_destIpAddr, uint16_t _destPort,
    uint16_t _clientLogicalAddr, uint16_t _serverLogicalAddr);

/**
 *
 * \brief Start DoIP Client connection asynchronously.
 *
 * An UDS application could invoke this function to start an allocated DoIP Client Entity with setting
 * the tolerant timeout for waiting for Routing Activation. The correct return code would be received if
 * Routing Activation Acknowledgement is received or it is out of timeout.
 * 
 * \return 0, if it is connected successfully, and 1 for otherwise
 * 
 * \param _entityId DoIP Client Entity ID
 * \param _timeoutInMs DoIP Client Connection timeout for Routing Activation Acknowledgement, it is limited
 * in (0, 5000] milliseconds, and 1000 ms as default
 */
uint32_t DoIP_StartClient(uint16_t _entityId, uint32_t _timeoutInMs);

/**
 *
 * \brief Set DoIP Client connection protocol version.
 *
 * The created DoIP entity protocol version would be 2019[0x03] by default, and could be changed by 
 * this function. It could only be invoked in ALLOCATED state, which means it is forbidden to change this 
 * parameter after connection established.
 * 
 * \return 0, if it is connected successfully, and 1 for otherwise
 * 
 * \param _entityId DoIP Client Entity ID
 * \param _version DoIP Protocol Version, only 2012[0x02] or 2019[0x03] is acceptable
 */
uint32_t DoIP_SetProtocolVersion(uint16_t _entityId, uint8_t _version);

/**
 *
 * \brief Set DoIP Client target functional address.
 *
 * The created DoIP entity would have a functional address as 0xE400 by default, and could be changed by 
 * this function. It could only be invoked in ALLOCATED state, which means it is forbidden to change this 
 * parameter after connection established.
 * 
 * \return 0, if it is connected successfully, and 1 for otherwise
 * 
 * \param _entityId DoIP Client Entity ID
 * \param _funcAddr DoIP Server Functional Address to set
 */
uint32_t DoIP_SetServerFuncAddress(uint16_t _entityId, uint16_t _funcAddr);

/**
 *
 * \brief Shutdown DoIP Client connection.
 *
 * A UDS application must call this function to shutdown DoIP Client Entity after
 * communication exits.
 * 
 * \param _entityId DoIP Client Entity ID
 */
void DoIP_ShutdownClient(uint16_t _entityId);

/**
 *
 * \brief Send UDS diagnostic request message as defined in 13400-2-2019 9.5
 *
 * A UDS application must call this function after intializing DoIP stack.
 * The input parameters _udsData and _udsDataLength should be the memory provided
 * by the caller to store the UDS message to send. The caller must ensure
 * the legality of this parameter for the real buffer provided in _udsData.
 * 
 * Note: the UDS message should be saved in Network Endian!!! (Big-Endian)
 * The DoIP stack will not process the UDS message later.
 * 
 * \return 0, if executed successfully, and 1 for otherwise
 *
 * \param _entityId DoIP Client Entity ID
 * \param _udsData Pointer to the memory which stores application UDS message.
 * \param _udsDataLength Length of UDS message in Bytes.
 */
uint32_t DoIP_SendDiagnosticRequest(uint16_t _entityId, uint8_t *_udsData, uint32_t _udsDataLength);

uint32_t DoIP_SendDiagnosticRequestGroup(uint16_t _entityId, uint8_t *_udsData, uint32_t _udsDataLength);
/**
 *
 * \brief Set a callback function to process received diagnostic response.
 *
 * A UDS application could call this function to register a callback function, which
 * would be invoked when received diagnostic response (Payload Type 0x8001). The callback
 * function only supports static function, and cannot support C++ non-static function.
 * If the application wants to use the object, please convert the object pointer to the 
 * callback function context, or transmit any structure based on user-defined. The context
 * would be passed to the callback function when invoked. NULL pointer is acceptable for
 * the callback function context if there is nothing to pass. The old fetch mechanism has
 * not been deleted. If the callback mechanism is registered, the callback will be executed
 * after receiving the message. If not registered, save it and wait for the application to
 * get it. The message passed in to the callback function does not need to be released in
 * the callback function implementation due to automatically release on the stack.
 *  
 * Note: Considering the performance, please do not execute complex time-consuming operations
 * in the callback function. it is recommended to set up a thread in the callback function to
 * complete it alone, otherwise it may affect subsequent message reading and cause many other
 * unknown issues. 
 * 
 * \return 0, if callback function has been registered successfully, and 1 for otherwise
 *
 * \param _entityId DoIP Client Entity ID, which must not be in UNUSED state
 * \param _func the callback function to register
 * \param _context user-defined function context, NULL pointer is acceptable.
 */
typedef void *CbkContext;
typedef void (* DiagRespCbkFunc)(uint8_t* msg, uint32_t msgLen, CbkContext context);
uint32_t DoIP_RegisterDiagRespCallbackFunction(uint16_t _entityId, DiagRespCbkFunc _func, CbkContext _context);


#ifdef __cplusplus
}
#endif
#endif /* DOIP_CLIENT_H */