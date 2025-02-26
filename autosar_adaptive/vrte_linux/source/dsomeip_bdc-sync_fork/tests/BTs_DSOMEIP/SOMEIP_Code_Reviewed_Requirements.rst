someip_code_reviewed_requirements
*********************************

.. test_spec:: someip_dynamic_RR_UDP Code Review
    :id: someip_dynamic_RR_UDP_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00751, PRS_SOMEIPSD_00752

        * PRS_SOMEIPSD_00751 is implemented in service_discovery_manager::on_udp_link_state_change()
        * PRS_SOMEIPSD_00752 is implemented in service_discovery_manager::on_udp_link_state_change()

.. test_spec:: someip_dynamic_Field Code Review
    :id: someip_dynamic_Field_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00179, PRS_SOMEIP_00180

        * PRS_SOMEIP_00179 and PRS_SOMEIP_00180 are implemented in ServiceMapping_h.ftl

.. test_spec:: someip_dynamic_UDP_Binding Code Review
    :id: someip_dynamic_UDP_Binding_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00137 

        * There is no restriction for IP fragmentation by someip/sd in udp_handler::init_udp() and udp_communicator::send_message()

.. test_spec:: someip_dynamic_Client_ID Code Review
    :id: someip_dynamic_Client_ID_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00702

        * PRS_SOMEIP_00702 is outputed in Machine_IT_MethodMultiClient_FS2_someip.json of IT_MethodMultiClient

.. test_spec:: someip_dynamic_Random_Request_Response_Delay Code Review
    :id: someip_dynamic_Random_Request_Response_Delay_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00421

        * PRS_SOMEIPSD_00421 is implemented in libsomeip/common/src/someip_utility.cpp::uint32_t someip_utility::get_random_num(uint32_t min, uint32_t max)
        * get_random_num(...) function takes as arguments uint32_t min and uint32_t max to have the minor and major margin where the number will be generated. "std::mt19937" is used to generate a random number between 2 margins specified before.
        * get_random_num(...) function is called for Request_Response_Delay in libsomeip_sd/src/service_discovery_manager.cpp line:3336

.. test_spec:: someip_endpoint_open_after_subscribe_ack Code Review
    :id: someip_endpoint_open_after_subscribe_ack_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00490

        * PRS_SOMEIPSD_00490 is implemented with the following process flow. "open as fast as possible" can only be checked by Code Review.

           #. application_gateway::on_rx_subscribe_ack
           #. someip_handler::init_multicast
           #. udp_handler::init_udp
           #. udp_handler::manage_socket
           #. protocol_handler::create_socket

.. test_spec:: events_are_mapped_corectly_to_eventGroups Code Review
    :id: events_are_mapped_corectly_to_eventGroups_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00366

        * PRS_SOMEIPSD_00421 is implemented in libsomeip/common/src/config_storer.cpp in function config_storer::store_services().
        * This function now checks if the events are included in at least one eventgroup.
        * This functionality is also tested with the follwoing UT created on DSomeIP side /tests/UTs/ConfigStorer_UT/ConfigStorer_UT.cpp (checkAllEventsInEventgroups_True, checkAllEventsInEventgroups_False).
        
.. test_spec:: TP_message_type_is_adapted_and_TP_flag_is_reset Code Review
    :id: TP_message_type_is_adapted_and_TP_flag_is_reset_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00746

        * TP message type is handled the same way as non TP message type, see msg type validation code: e_return_code someip_validator::is_valid_msg_type(ara::core::Vector<uint8_t>& msg_vec).
        * TP flag is reset on initialization of the received buffer, see method: void tp_handler::init_rx_buffer(rx_buffer_ptr_t& p_tp_base, const byte_vector_t& p_rx_message).

.. test_spec:: TP_message_correctly_reassembled_up_to_configured_size Code Review
    :id: TP_message_correctly_reassembled_up_to_configured_size_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00744

        * TP message reassemble mechanism does not accept duplicated or overlapping segments so the full size of the reassembled message can't be bigger then the original length.
        * See method inline bool tp_handler::is_within_reorder_range(rx_buffer_ptr_t& p_tp_base, const length_t p_rx_offset).

.. test_spec:: someip_dynamic_Random_Initial_Wait_Delay Code Review
    :id: someip_dynamic_Random_Initial_Wait_Delay_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00805

        * PRS_SOMEIPSD_00805 is implemented in libsomeip/common/src/someip_utility.cpp::uint32_t someip_utility::get_random_num(uint32_t min, uint32_t max)
        * get_random_num(...) function takes as arguments uint32_t min and uint32_t max to have the minor and major margin where the number will be generated. "std::mt19937" is used to generate a random number between 2 margins specified before.
        * get_random_num(...) function is called for initial_wait_delay in libsomeip_sd/service_discovery/src/tx_find_service.cpp line:433 for find_service and libsomeip_sd/service_discovery/src/tx_offer_service.cpp line:440 for offer_service
        * as get_random_num(...) is called once for offer_service(server) and once for find_service(client) the value will be generated random for client and server and that's why value is different

.. test_spec:: someip_dynamic_Shutdown_Behavior Code Review
    :id: someip_dynamic_Shutdown_Behavior_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00428

        * PRS_SOMEIPSD_00428 is tested in IT_DSOMEIP_Dynamic_Shutdown_Behavior, however, because the requirement is intrusive, this review adds more evidence that existing subscriptions/subscribers are deleted in case of StopOffer on the service.
        * In service_discovery_manager::create_stop_offer_message(...), rx_unsubscribe_all(rx_subscriber_list) is called.
        * In service_discovery_manager::local_stop_offer_service(...), the eventgroup list is traversed and del_rx_subscribe(...) is called for each eventgroup.
        * In service_discovery_manager::on_udp_link_state_change(...), when the link goes, after calling tx_offer.second->stop_offer_service(), also rx_unsubscribe_all(rx_subscriber_list, true) is called.

.. test_spec:: TP_interleaving_of_different_messages Code Review
    :id: TP_interleaving_of_different_messages_Code_Review
    :status: accepted
    :tests: PRS_SOMEIP_00750

        * TP message reassemble mechanism does not accept segments with different SessionID for the same MessageID, interleaving of segments in this case is not possible.
        * See method void tp_handler::process_rx_tp_message(...), when current sessionID is bigger than current buffer sessionID the buffer is cleared and a new message is considered.

.. test_spec:: Flags_of_someipsd_field Code Review
    :id: Flags_of_someipsd_field_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00254, PRS_SOMEIPSD_00259, PRS_SOMEIPSD_00540

        * PRS_SOMEIPSD_00254 is implemented in libsomeip_sd/message/src/message_sd_impl.cpp in function set_reboot_flag(bool enabled) line 185 where is set the reboot flag.
        * The order of all bits in the SOMEIPSD Flags is implemented in libsomeip_sd/message/src/message_sd_impl.cpp line 385 where the application fix flags in that order : reboot first, unicast seconds and eidsc third.
        * PRS_SOMEIPSD_00259 is implemeted in libsomeip_sd/message/src/message_sd_impl.cpp in function set_unicast_flag(bool enabled) line 194 where is set the unicast flag.
        * PRS_SOMEIPSD_00540 is verified by the constructor libsomeip_sd/message/src/message_sd_impl.cpp line 36 when the unicast_flag is initialized by 1 and the reason that set_unicast_flag(bool enabled) never called, so value never change from 1.

.. test_spec:: Different_reboot_flag_for_every_sender_receiver_relation Code Review
    :id: Different_reboot_flag_for_every_sender_receiver_relation_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00255, PRS_SOMEIPSD_00450, PRS_SOMEIPSD_00631, PRS_SOMEIPSD_00256

        * PRS_SOMEIPSD_00255 is verified by the constructor libsomeip_sd/message/src/message_sd_impl.cpp, function "message_sd_impl" where is set to True initialy and reboot is made in libsomeip_sd/routing/src/sd_map_handler.cpp, function "get_tx_session_id" when session_id is set to 0x01 and reboot_flag to False.
        * PRS_SOMEIPSD_00631 and PRS_SOMEIPSD_00256 is implemented in libsomeip_sd/routing/src/sd_map_handler.cpp update_rx_reboot(ip_endpoint_t src_endpoint, ip_endpoint_t dst_endpoint) line: 915.
        * As arguments function has src endpoint and dst endpoint from where the function takes ip addresses for each peer to peer and multicast receive and sending.
        * Function update_rx_reboot is called in libsomeip_sd/src/service_discovery_manager.cpp line 3636 in function update_rx_reboot when the reboot is detected.

.. test_spec:: Reboot_detection Code Review
    :id: Reboot_detection_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00258

        * Reboot detection is implemented in libsomeip_sd/src/service_discovery_manager.cpp function check_reboot line 3595.
        * The conditions from PRS to detect if the reboot is detected is done on line 3589 where app take the decision if it is reboot or not.

.. test_spec:: Format_of_options_are_correct Code Review
    :id: Format_of_options_are_correct_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00273

        * PRS_SOMEIPSD_00273 is implemented in libsomeip_sd/message/src/option_impl.cpp::void option_impl::vector_get_option_common_fields(vector_converter_impl& option_byte_vector)
        * In libsomeip_sd/message/src/ip_option_impl.cpp::void ip_option_impl::vector_get_ip_option(...) is called vector_get_option_common_fields(...)

.. test_spec:: Undefined_bits_within_the_Flag_field Code Review
    :id: Undefined_bits_within_the_Flag_field_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00702

        * In libsomeip_sd/message/src/message_sd_impl.cpp::set_reboot_flag(...),set_unicast_flag(...),set_eidc_flag(...) are set the first 3 bits of the Flag field.There is nothing specified about the undefined bits within the flag field.
        * The only way to verify the prs is to set those bits to 1 and show that they are ignored.

.. test_spec:: Reserved_and_special_ServiceIDs Code Review
    :id: Reserved_and_special_ServiceIDs_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00515

        * In libsomeip/common/src/config_storer.cpp, method bool config_storer::add_application_value(ara::core::StringView& name, const char* value) checks if the seviceId is within the allowed range.

.. test_spec:: Reserved_and_special_InstanceIDs Code Review
    :id: Reserved_and_special_InstanceIDs_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00516

        * In libsomeip/common/src/config_storer.cpp, method bool config_storer::add_application_value(ara::core::StringView& name, const char* value) checks if the instanceId is within the allowed range.

.. test_spec:: Reserved_and_special_MethodIDs_and_EventIDs Code Review
    :id: Reserved_and_special_MethodIDs_and_EventIDs_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00517

        * In libsomeip/common/src/config_storer.cpp, method bool config_storer::add_application_value(ara::core::StringView& name, const char* value) checks if the methodId is within the allowed range.
        * In libsomeip/common/src/config_storer.cpp, method bool config_storer::add_services_event_value(ara::core::StringView& name, const char* value) checks if the eventId is within the allowed range.

.. test_spec:: Reserved_and_special_EventGroupIDs Code Review
    :id: Reserved_and_special_EventGroupIDs_Code_Review
    :status: accepted
    :tests: PRS_SOMEIPSD_00531

        * In libsomeip/common/src/config_storer.cpp, method bool config_storer::add_services_eventgroup_value(ara::core::StringView& name, const char* value) checks if the eventgroupId is within the allowed range.

Code Review Results
-------------------

.. test-file:: Code_Review Results
    :file: data/SOMEIP_Code_Review_results.xml
    :id: Code_Review_Results
    :auto_suites:
    :auto_cases:
