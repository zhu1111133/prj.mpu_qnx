/* PRQA S 1-9999 EOF # test process, do not include any feature */
#include <atomic>
#include <csignal>
#include <iostream>
#include <thread>

#include "Test.h"
#include "TestCases.h"
#include "TestAsw.h"
#include "Testgateway.h"
#include "TestCalib.h"
#include "TestCamera.h"
#include "TestUpdate.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/runtime.h"
#include "DiagLog.h"

namespace Executable {
static std::atomic<bool> stopMain{false};
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
} // namespace Executable


static void taskHook(uint32_t eventid, uint32_t eventStatus)
{

    TestEvent::getInstance().setEventStatus(static_cast<uint16_t>(eventid), static_cast<uint8_t>(eventStatus));
};

int main(int argc, char* argv[])
{
    static_cast<void>(argc);
    const std::string APP_NAME{"/EvMTest"}; // unique identifier

    DiagLogger& logger = DiagLogger::createDiagLogger("ExeEvMTest", "ExeEvMTest", ara::log::LogLevel::kVerbose);
    // logger.setLimitLevel(DiagLogLevel::DIAG_LOG_LEVEL_VERBOSE);
    logger.setLimitLevel(DiagLogLevel::DIAG_LOG_LEVEL_DEBUG);

    DIAG_LOG_V << " TESTING VERBOSE ";
    DIAG_LOG_D << " TESTING DEBUG ";
    DIAG_LOG_I << " TESTING INFO ";
    DIAG_LOG_W << " TESTING WARNING ";
    DIAG_LOG_E << " TESTING ERROR ";

    // Initalize adaptive AUTOSAR middleware components
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec{rt.Error()};
        DIAG_LOG_E << "ara::core could not be initialized. Error: " << ec.Message() << "[" << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME)); // This function initialises COM-Runtime

    DIAG_LOG_I << "main: Create instance";

    // ara::com::InstanceIdentifier l_instance_test("2");
    // TestEvent test(l_instance_test);


    std::signal(SIGINT, &Executable::signalHandler);
    std::signal(SIGTERM, &Executable::signalHandler);

    std::vector<TaskThread> threadTasks =
    {
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true),
        TaskThread(true)
    };

    if (0 == strncmp("-s", argv[1], 2))
    {
        TestEvent::getInstance();

        DIAG_LOG_I << "Start triger set event";
        int eventid = std::stoi(argv[2]);
        int eventStatus = std::stoi(argv[3]);
        DIAG_LOG_D << "eventid:" << eventid;
        DIAG_LOG_D << "eventStatus:" << eventStatus;

        TestEvent::getInstance().setEventStatus(static_cast<uint16_t>(eventid), static_cast<uint8_t>(eventStatus));
    }

    if (0 == strncmp("-v", argv[1], 2))
    {
        TestEvent::getInstance();

        DIAG_LOG_I << "Start triger set event";
        int eventid = std::stoi(argv[2]);
        int eventStatus = std::stoi(argv[3]);
        DIAG_LOG_D << "eventid:" << eventid;
        DIAG_LOG_D << "eventStatus:" << eventStatus;

        Vector_EventListItem faults{
        {.EVENT_ID = EventID_type::FAULT_FRL_LCR_Hdr_BlockCount, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED}};

        for(int i = 0; i < eventid; i++)
        {
            EventID_type event_id = static_cast<EventID_type>(i);
            EventStatus_type event_st = static_cast<EventStatus_type>(eventStatus);
            struct EventListItem fault_evt{event_id, event_st};
            faults.push_back(fault_evt);
        }
      
        // std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        TestEvent::getInstance().setEventStatusVector(faults);
    }

    if (0 == strncmp("-a", argv[1], 2))
    {
        TestAsw::getInstance();
        DIAG_LOG_I << "Start triger set event";
        int eventid = std::stoi(argv[2]);
        int eventStatus = std::stoi(argv[3]);
        DIAG_LOG_D << "eventid:" << eventid;
        DIAG_LOG_D << "eventStatus:" << eventStatus;

        std::vector<FaultEventListItem> obj =
        {
            {EFaultEventId::FAULT_CALIB_DATA_INVALID_FWC,EFaultEventStatus::FAULT_STATUS_FAILED},
        };

        obj[0].FAULTEVENT_ID = static_cast<EFaultEventId>(eventid);
        obj[0].FAULTEVENT_STATUS = static_cast<EFaultEventStatus>(eventStatus);

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

        TestAsw::getInstance().receiveMsg(obj);
    }

    if (0 == strncmp("-p", argv[1], 2))
    {
        TestEvent::getInstance();

        DIAG_LOG_I << "Start pressure test for event handler";
        int testcase = std::stoi(argv[2]);
        DIAG_LOG_D << "testcase:" << testcase;

        switch (testcase)
        {
            case 0:
            {
                uint32_t event =static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // counter 3/3 for thread0
                auto case3_3 = std::vector<std::tuple<EventStatus_type, uint32_t>>{
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 10u)
                };

                for(const auto& c : case3_3)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[0].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[0].runTask();

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // counter 3/3 for thread1
                for(const auto& c : case3_3)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[1].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[1].runTask();

                auto case3_5 = std::vector<std::tuple<EventStatus_type, uint32_t>>{
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED,10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 10u)
                };

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // counter 3/5 for thread2
                for(const auto& c : case3_5)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[2].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[2].runTask();

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // counter 3/5 for thread3
                for(const auto& c : case3_5)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[3].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[3].runTask();

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // counter 3/5 for thread4
                for(const auto& c : case3_5)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[4].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[4].runTask();

                auto case_120_120 = std::vector<std::tuple<EventStatus_type, uint32_t>>{
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 130u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 130u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 100u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 30u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 100u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 130u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 110u)
                };

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // timer 120/120 for thread5
                for(const auto& c : case_120_120)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[5].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[5].runTask();

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // timer 120/120 for thread6
                for(const auto& c : case_120_120)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[6].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[6].runTask();

                auto case_120_180 = std::vector<std::tuple<EventStatus_type, uint32_t>>{
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 10u),
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),    // waiting event metured for 130ms
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 130u),    // 190
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 190u),    // 100
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 100u),     // 20
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 30u),     // 170
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 170u),    // 130
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PASSED, 130u),        // 10
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREPASSED, 10u),       // 10
                    std::make_tuple(EventStatus_type::FAULT_STATUS_PREFAILED, 10u),        // 170
                    std::make_tuple(EventStatus_type::FAULT_STATUS_FAILED, 170u)
                };

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // timer 120/180 for thread7
                for(const auto& c : case_120_180)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[7].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[7].runTask();


                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // timer 120/180 for thread8
                for(const auto& c : case_120_180)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[8].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[8].runTask();

                event = static_cast<uint32_t>(EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error);  // timer 120/180 for thread9
                for(const auto& c : case_120_180)
                {
                    TaskHandler tskHnd = [&event, &c]()
                    {
                        taskHook(event, static_cast<uint32_t>(std::get<0>(c)));
                    };
                    threadTasks[9].addTask(Task(std::get<1>(c), tskHnd));
                }
                threadTasks[9].runTask();
                break;
            }
            case 1:
            {
                for(uint32_t i = 0; i < static_cast<uint32_t>(EventID_type::EVNET_MAXVALUE); i++)
                {
                    TaskHandler tskHnd = [i]()
                    {
                        taskHook(i, 1u);
                    };
                    threadTasks[0].addTask(Task(1u, static_cast<TaskHandler>(tskHnd)));
                }
                threadTasks[0].runTask();
                break;
            }
            default:
                break;
        }

    }
    if(0 == strncmp("-t", argv[1], 2))
    {
        TestEvent::getInstance();

        TestEvent::getInstance().checkItcMsgStatus();
    }

    if(0 == strncmp("-b",argv[1], 2))
    {
        TestEvent::getInstance();
        int eventid = std::stoi(argv[2]);
        int eventStatus = std::stoi(argv[3]);
        DIAG_LOG_D << "eventid:" << eventid;
        DIAG_LOG_D << "eventStatus:" << eventStatus;
        TestEvent::getInstance().setEventToMcu(static_cast<uint16_t>(eventid), static_cast<uint8_t>(eventStatus));
    }

    if(0 == strncmp("-d",argv[1], 2))
    {
        Testgateway::getInstance();
        TestCalib::getInstance();
        TestCamera::getInstance();
    }

    if(0 == strncmp("-e",argv[1], 2))
    {
        TestEvent::getInstance().setFidSatetyEvent(std::stoi(argv[2]));
    }

    if(0 == strncmp("-f",argv[1], 2))
    {
        TestUpdate::getInstance();
    }

    if (0 == strncmp("-h", argv[1], 2))
    {
        std::cout << "parmeter1 -s is start" << std::endl;
        std::cout << "parmeter2 1 is evend id" << std::endl;
        std::cout << "parmeter3 1 is evend status" << std::endl;

        std::cout << "parmeter1 -p is start pressure test" << std::endl;
        std::cout << "parmeter2 is test case" << std::endl;

        std::cout << "parmeter1 -a is asw start" << std::endl;
        std::cout << "parmeter2 1 is asw evend id" << std::endl;
        std::cout << "parmeter3 1 is asw evend status" << std::endl;

        std::cout << "parmeter1 -v is asw start" << std::endl;
        std::cout << "parmeter2 1 is asw evend id" << std::endl;
        std::cout << "parmeter3 1 is asw evend status" << std::endl;

        std::cout << "parmeter1 -t is shadowmode start" << std::endl;

        std::cout << "parmeter1 -b is mcu event insert start" << std::endl;

        std::cout << "parmeter1 -d is skeleton start" << std::endl;
    }


    while (Executable::stopMain == false)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    DIAG_LOG_I << "Main: Stopped!";

    // Shutdown the components

    DIAG_LOG_I << "Main: Return";
    ara::core::Deinitialize();
    return 0;
}
