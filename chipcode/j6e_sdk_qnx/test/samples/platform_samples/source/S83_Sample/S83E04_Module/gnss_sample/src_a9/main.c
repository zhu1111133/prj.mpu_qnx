#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "types.h"
#include "update.h"
#include "version.h"
#include "platform.h"
#include "updateCore.h"

//! Print usage of tool to console
void Usage(void);

//! Return codes
typedef enum RETURNCODE_e
{
    SUCCESS = 0,        //!< return code in case of success
    ERROR_ARGUMENTS,    //!< return code in case of argument errors
    ERROR_UPDATE        //!< return code in case of update failure
} RETURNCODE_t;

//! Command line arguments
typedef struct CL_ARGUMENTS_s
{
    const char*     BinaryFileName;     //!< Filename of binary firmware image
    const char*     FlashDefFileName;   //!< Filename of flash definition file
    const char*     FisFileName;        //!< Filename of the FIS file
    const char*     ComPort;            //!< COM port name
    unsigned int    Baudrate;           //!< Baudrate for serial port (commanding to safeboot)
    unsigned int    BaudrateSafe;       //!< Baudrate for serial port (after starting safeboot)
    unsigned int    BaudrateUpd;        //!< Baudrate for serial port (performing update)
    BOOL            DoSafeBoot;         //!< Command safeboot start before update
    BOOL            DoReset;            //!< Reset receiver after FW update
    int             Verbose;            //!< Verbose mode
    BOOL            Autobaud;           //!< Autobaud on safeboot identification
    BOOL            EraseWholeFlash;    //!< Erase whole flash (always set to 1)
    BOOL            EraseOnly;          //!< Perform only erase operation
    BOOL            TrainingSequence;   //!< Training sequence
    BOOL            fisOnly;            //!< Program only the FIS image to the flash device
    BOOL            chipErase;          //!< Do a chip erase instead of sector erases
    BOOL            noFisMerging;       //!< Don't merge the image with anything
    unsigned int    updateRam;          //!< Update RAM
    BOOL            usbAltMode;         //!< Use USB alternative mode
    SMBE_TYPE_t     smbe;               //!< SMBE type
} CL_ARGUMENTS_t;
typedef CL_ARGUMENTS_t* CL_ARGUMENTS_pt; //!< pointer to CL_ARGUMENTS_t type

//! Argument enumeration
typedef enum ARG_e
{
    UNKNOWN_ARG = 0,    //!< Unknown
    FLASH,              //!< Do firmware flash
    HELP,               //!< Help request
    PPS,                //!< Do sync reset
    TEST,               //!< Do test
    DEV_A9,             //!< Sample device is A9
    DEV_D9,             //!< Sample device is D9
} ARG_t;
typedef ARG_t* ARG_pt; //!< pointer to ARG_t type

//! Arguments association
typedef struct ARG_ASSOC_s
{
    const char* argstr;     //!< argument string from CL
    ARG_t       argass;     //!< associated argument type
} ARG_ASSOC_t;
typedef ARG_ASSOC_t* ARG_ASSOC_pt; //!< pointer to ARG_ASSOC_t type

//! defaults if no command line arguments provided
const CL_ARGUMENTS_t SBME1args =
{
    "/system/tools/gnss_sample/firmware/UBX_A9_SME_010602FINAL00_L1L5_SBME1.3fcb86b8d2d3b95554f7e0e850f4af32.bin",                  //BinaryFileName
    "",                  //FlashDefFileName
    "",         //FisFileName
    "/dev/io-spi/spi0/dev0",       //ComPort
    0,                //Baudrate
    0,                //BaudrateSafe
    0,              //BaudrateUpd
    FALSE,                //DoSafeBoot
    FALSE,                //DoReset
    1,                   //Verbose
    FALSE,               //Autobaud
    FALSE,                //EraseWholeFlash
    FALSE,               //EraseOnly
    FALSE,                //Send training sequence
    FALSE,               //FisOnly
    FALSE,               //ChipErase
    TRUE,               //NoFisMerging
    TRUE,               //UpdateRam
    FALSE,               //usbAltMode
    SMBE1,                  //SMBE type
};

const CL_ARGUMENTS_t SBME2args =
{
    "/system/tools/gnss_sample/firmware/UBX_A9_SME_010602FINAL00_L1L5_SBME2.b20c28fb638f15e94f3f64856d51dc39.bin",                  //BinaryFileName
    "",                  //FlashDefFileName
    "",         //FisFileName
    "/dev/io-spi/spi1/dev0",       //ComPort
    0,                //Baudrate
    0,                //BaudrateSafe
    0,              //BaudrateUpd
    FALSE,                //DoSafeBoot
    FALSE,                //DoReset
    1,                   //Verbose
    FALSE,               //Autobaud
    FALSE,                //EraseWholeFlash
    FALSE,               //EraseOnly
    FALSE,                //Send training sequence
    FALSE,               //FisOnly
    FALSE,               //ChipErase
    TRUE,               //NoFisMerging
    TRUE,               //UpdateRam
    FALSE,               //usbAltMode
    SMBE2,                  //SMBE type
};

const CL_ARGUMENTS_t D9args =
{
    "/system/tools/gnss_sample/firmware/JU_EXT_105_LB_PMP_DCDC.7801fead9dedc6108d9d1f607c8eaa93.bin",                  //BinaryFileName
    "",                  //FlashDefFileName
    "",         //FisFileName
    "/dev/ser1",       //ComPort
    9600,                //Baudrate
    9600,                //BaudrateSafe
    460800,              //BaudrateUpd
    TRUE,                //DoSafeBoot
    TRUE,                //DoReset
    1,                   //Verbose
    FALSE,               //Autobaud
    FALSE,                //EraseWholeFlash
    FALSE,               //EraseOnly
    TRUE,                //Send training sequence
    FALSE,               //FisOnly
    FALSE,               //ChipErase
    TRUE,               //NoFisMerging
    TRUE,               //UpdateRam
    FALSE,               //usbAltMode
    D9,                  //SMBE type
};

//! known arguments and according identifier
static ARG_ASSOC_t knownArgs[] =
{
    {"--update",    FLASH          },
    {"--test",      TEST           },
    {"--pps",       PPS            },
    {"--help",      HELP           },
    {"--A",         DEV_A9         },
    {"--D",         DEV_D9         },
};

void Usage(void)
{
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("NAME\n");
        MESSAGE_PLAIN("     - BOSCH gnss firmware update and test tool\n");
        MESSAGE_PLAIN("     - based on u-blox GNSS receiver firmware update tool v%s\n", PRODUCTVERSTR);
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("DESCRIPTION\n");
        MESSAGE_PLAIN("    Perform flash firmware update of u-blox GNSS receivers (u-blox A9940 and u-blox D9740).\n");
        MESSAGE_PLAIN("    The tool can be also used to do loop test of once polling(for A9) and polling gnss version of 1 Hz frequency(for D9).\n");
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("SYNOPSIS\n");
        MESSAGE_PLAIN("    [--help] [--A/D] [--update] [--test] [--pps]\n");
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("EXIT STATUS\n");
        MESSAGE_PLAIN("    0 on success\n");
        MESSAGE_PLAIN("    1 if invalid arguments provided\n");
        MESSAGE_PLAIN("    2 if update failed\n");
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("OPTIONS\n");
        MESSAGE_PLAIN("    --help       display help\n");
        MESSAGE_PLAIN("    --A          specify gnss device to A9\n");
        MESSAGE_PLAIN("    --D          specify gnss device to D9\n");
        MESSAGE_PLAIN("    --update     do gnss firmware flash\n");
        MESSAGE_PLAIN("    --test       do gnss version poll test\n");
        MESSAGE_PLAIN("    --pps        do sync reset to let timepulse start\n");
        MESSAGE_PLAIN("\n");
}

//! Map the option to an enumeration type
/*!
    \param  arg         option from command line
    \return enumeration type of argument if available, #UNKNOWN_ARG else
*/
ARG_t GetArgAssociation(char const * arg)
{
    unsigned int idx = 0;
    while (idx < sizeof(knownArgs)/sizeof(*knownArgs))
    {
        if (strcmp(arg, knownArgs[idx].argstr) == 0)
        {
            return knownArgs[idx].argass;
        }
        idx++;
    }
    return UNKNOWN_ARG;
}

//! Parse the command line arguments
int ParseArguments(IN int argc, IN char const * const argv[])
{
    ARG_t option = UNKNOWN_ARG;
    int arg, ret = 0;
    bool f_dev = false;

    for (arg=1; arg < argc; arg++)
    {
        if (argv[arg][0] == '-' && argv[arg][1] == '-' && argv[arg][2] != '\0')
        {
            option = GetArgAssociation(argv[arg]) ;
            if (option == UNKNOWN_ARG)
            {
                MESSAGE_PLAIN("Unknown Argument: %s\n", argv[arg]);
                Usage();
                return 0;
            }
            else if (option == HELP)
            {
                Usage();
                return 0;
            }

            if (f_dev)
            {}
            else if (option == DEV_A9)
            {
                MESSAGE_PLAIN("Specify gnss device to A9.\n");
                ret |= (0x1 << 4);
                f_dev = true;
            }
            else if (option == DEV_D9)
            {
                MESSAGE_PLAIN("Specify gnss device to D9.\n");
                ret |= (0x1 << 5);
                f_dev = true;
            }
            else
            {
                MESSAGE_PLAIN("Pls specify gnss device via arg '--A' or '--D'!!!\n");
                return 0;
            }

            if (option == FLASH)
            {
                MESSAGE_PLAIN("Will do flash soon...\n");
                ret |= (0x1 << 0);
            }
            else if (option == TEST)
            {
                MESSAGE_PLAIN("Will do test soon...\n");
                ret |= (0x1 << 1);
            }
            else if (option == PPS)
            {
                MESSAGE_PLAIN("Will do sync reset soon...\n");
                ret |= (0x1 << 2);
            }
        }
        else
        {
            MESSAGE_PLAIN("Unknown Argument: %s\n", argv[arg]);
            Usage();
            return 0;
        }
    }
    if (ret == 0)
    {
        Usage();
    }

    return ret;
}

int main(int argc, char* argv[])
{
    CL_ARGUMENTS_t clArgs, clArgs2, clArgsD9;
    BOOL success = FALSE;
    char retry = 3, retry2 = 3;
    int ret;

    memcpy(&clArgs, (void*)&SBME1args, sizeof(clArgs));
    memcpy(&clArgs2, (void*)&SBME2args, sizeof(clArgs2));
    memcpy(&clArgsD9, (void*)&D9args, sizeof(clArgsD9));

    ret = ParseArguments(argc, (const char * const*) argv);
    if((ret & 0x10) && (ret & 0x01))
    {
        /* Update SBME1 */
        printf("----------CMD line arguments-----------\n"                                                          );
        printf("SBME1 Image file:        %s\n", clArgs.BinaryFileName                                                     );
        printf("SBME1 Flash:             %s\n", (strlen(clArgs.FlashDefFileName)?clArgs.FlashDefFileName:"<compiled-in>") );
        printf("SBME1 Fis:               %s\n", clArgs.FisFileName                                                        );
        printf("SBME1 Port:              %s\n", clArgs.ComPort                                                            );
        printf("SBME1 Baudrates:         %u/%u/%u\n", clArgs.Baudrate, clArgs.BaudrateSafe, clArgs.BaudrateUpd            );
        printf("SBME1 Safeboot:          %i\n", clArgs.DoSafeBoot                                                         );
        printf("SBME1 Reset:             %i\n", clArgs.DoReset                                                            );
        printf("SBME1 AutoBaud:          %i\n", clArgs.Autobaud                                                           );
        printf("SBME1 Verbose:           %i\n", clArgs.Verbose                                                            );
        printf("SBME1 Erase all:         %i\n", clArgs.EraseWholeFlash                                                    );
        printf("SBME1 Erase only:        %i\n", clArgs.EraseOnly                                                          );
        printf("SBME1 Training sequence: %i\n", clArgs.TrainingSequence                                                   );
        printf("SBME1 Chip erase:        %i\n", clArgs.chipErase                                                          );
        printf("SBME1 Merging FIS:       %i\n", clArgs.noFisMerging                                                       );
        printf("SBME1 Update RAM:        %u\n", clArgs.updateRam                                                          );
        printf("SBME1 Use USB alt:       %i\n", clArgs.usbAltMode);
        printf("---------------------------------------\n");

        do {
            success = UpdateFirmware(clArgs.BinaryFileName,
                clArgs.FlashDefFileName,
                clArgs.FisFileName,
                clArgs.ComPort,
                clArgs.Baudrate,
                clArgs.BaudrateSafe,
                clArgs.BaudrateUpd,
                clArgs.DoSafeBoot,
                clArgs.DoReset,
                clArgs.Autobaud,
                clArgs.EraseWholeFlash,
                clArgs.EraseOnly,
                clArgs.TrainingSequence,
                clArgs.chipErase,
                clArgs.noFisMerging,
                clArgs.updateRam,
                clArgs.usbAltMode,
                clArgs.Verbose,
                clArgs.fisOnly,
                clArgs.smbe);

                printf("[%s]Firmware Update SBME1 retry %d %s\n", LOG_TAG_GNSS, retry, (success) ? "SUCCESS\n" :"FAILED\n");
                if (success)
                {
                    break;
                }
        } while(retry > 0 && retry--);

        if(success)
            printf("[%s]Firmware Update SBME1 Success!\n", LOG_TAG_GNSS);
        else
            printf("[%s]Firmware Update SBME1 Failed!\n", LOG_TAG_GNSS);

        /* Update SBME2 */
        printf("----------CMD line arguments-----------\n"                                                          );
        printf("SBME2 Image file:        %s\n", clArgs2.BinaryFileName                                                     );
        printf("SBME2 Flash:             %s\n", (strlen(clArgs2.FlashDefFileName)?clArgs2.FlashDefFileName:"<compiled-in>") );
        printf("SBME2 Fis:               %s\n", clArgs2.FisFileName                                                        );
        printf("SBME2 Port:              %s\n", clArgs2.ComPort                                                            );
        printf("SBME2 Baudrates:         %u/%u/%u\n", clArgs2.Baudrate, clArgs2.BaudrateSafe, clArgs2.BaudrateUpd            );
        printf("SBME2 Safeboot:          %i\n", clArgs2.DoSafeBoot                                                         );
        printf("SBME2 Reset:             %i\n", clArgs2.DoReset                                                            );
        printf("SBME2 AutoBaud:          %i\n", clArgs2.Autobaud                                                           );
        printf("SBME2 Verbose:           %i\n", clArgs2.Verbose                                                            );
        printf("SBME2 Erase all:         %i\n", clArgs2.EraseWholeFlash                                                    );
        printf("SBME2 Erase only:        %i\n", clArgs2.EraseOnly                                                          );
        printf("SBME2 Training sequence: %i\n", clArgs2.TrainingSequence                                                   );
        printf("SBME2 Chip erase:        %i\n", clArgs2.chipErase                                                          );
        printf("SBME2 Merging FIS:       %i\n", clArgs2.noFisMerging                                                       );
        printf("SBME2 Update RAM:        %u\n", clArgs2.updateRam                                                          );
        printf("SBME2 Use USB alt:       %i\n", clArgs2.usbAltMode);
        printf("---------------------------------------\n");

        do {
            success = UpdateFirmware(clArgs2.BinaryFileName,
                clArgs2.FlashDefFileName,
                clArgs2.FisFileName,
                clArgs2.ComPort,
                clArgs2.Baudrate,
                clArgs2.BaudrateSafe,
                clArgs2.BaudrateUpd,
                clArgs2.DoSafeBoot,
                clArgs2.DoReset,
                clArgs2.Autobaud,
                clArgs2.EraseWholeFlash,
                clArgs2.EraseOnly,
                clArgs2.TrainingSequence,
                clArgs2.chipErase,
                clArgs2.noFisMerging,
                clArgs2.updateRam,
                clArgs2.usbAltMode,
                clArgs2.Verbose,
                clArgs2.fisOnly,
                clArgs2.smbe);

                printf("[%s]Firmware Update SBME2 retry %d %s\n", LOG_TAG_GNSS, retry2, (success) ? "SUCCESS\n" :"FAILED\n");
                if (success)
                {
                    break;
                }
        } while(retry2 > 0 && retry2--);

        if(success)
            printf("[%s]Firmware Update SBME2 Success!\n", LOG_TAG_GNSS);
        else
            printf("[%s]Firmware Update SBME2 Failed!\n", LOG_TAG_GNSS);
    }

    if((ret & 0x20) && (ret & 0x01))
    {
        printf("----------CMD line arguments-----------\n"                                                          );
        printf("Image file:        %s\n", D9args.BinaryFileName                                                     );
        printf("Flash:             %s\n", (strlen(D9args.FlashDefFileName)?D9args.FlashDefFileName:"<compiled-in>") );
        printf("Fis:               %s\n", D9args.FisFileName                                                        );
        printf("Port:              %s\n", D9args.ComPort                                                            );
        printf("Baudrates:         %u/%u/%u\n", D9args.Baudrate, D9args.BaudrateSafe, D9args.BaudrateUpd            );
        printf("Safeboot:          %i\n", D9args.DoSafeBoot                                                         );
        printf("Reset:             %i\n", D9args.DoReset                                                            );
        printf("AutoBaud:          %i\n", D9args.Autobaud                                                           );
        printf("Verbose:           %i\n", D9args.Verbose                                                            );
        printf("Erase all:         %i\n", D9args.EraseWholeFlash                                                    );
        printf("Erase only:        %i\n", D9args.EraseOnly                                                          );
        printf("Training sequence: %i\n", D9args.TrainingSequence                                                   );
        printf("Chip erase:        %i\n", D9args.chipErase                                                          );
        printf("Merging FIS:       %i\n", D9args.noFisMerging                                                       );
        printf("Update RAM:        %u\n", D9args.updateRam                                                          );
        printf("Use USB alt:       %i\n", D9args.usbAltMode);
        printf("---------------------------------------\n");

        do {
            success = UpdateFirmware(D9args.BinaryFileName,
                D9args.FlashDefFileName,
                D9args.FisFileName,
                D9args.ComPort,
                D9args.Baudrate,
                D9args.BaudrateSafe,
                D9args.BaudrateUpd,
                D9args.DoSafeBoot,
                D9args.DoReset,
                D9args.Autobaud,
                D9args.EraseWholeFlash,
                D9args.EraseOnly,
                D9args.TrainingSequence,
                D9args.chipErase,
                D9args.noFisMerging,
                D9args.updateRam,
                D9args.usbAltMode,
                D9args.Verbose,
                D9args.fisOnly,
                D9args.smbe);

                printf("[%s]Firmware Update D9 retry %d %s\n", LOG_TAG_GNSS, retry, (success) ? "SUCCESS\n" :"FAILED\n");
                if (success)
                {
                    break;
                }
        } while(retry > 0 && retry--);

        if(success)
            printf("[%s]Firmware Update D9 Success!\n", LOG_TAG_GNSS);
        else
            printf("[%s]Firmware Update D9 Failed!\n", LOG_TAG_GNSS);
    }

    if((ret & 0x10) && (ret & 0x02))
    {
        printf("SMBE Port1: %s, Port2: %s\n", clArgs.ComPort, clArgs2.ComPort);
        success = DoPollTest(clArgs.ComPort, clArgs2.ComPort);
        printf("DoPollTest exit, success = %d\n", success);
    }

    if((ret & 0x20) && (ret & 0x02))
    {
        printf("D9 Port: %s\n", clArgs.ComPort);
        success = DoPollVersion(clArgs.ComPort);
        printf("DoPollVersion exit, success = %d\n", success);
    }

    if((ret & 0x10) && (ret & 0x04))
    {
        printf("SMBE Port1: %s, Port2: %s\n", clArgs.ComPort, clArgs2.ComPort);
        success = DoSyncReset(clArgs.ComPort, clArgs2.ComPort);
        printf("DoSyncReset exit, success = %d\n", success);
    }
    if((ret & 0x20) && (ret & 0x04))
    {
        printf("Sorry, D9 doesn't support pps sync reset\n");
    }

    // indicate the outcome of the firmware update process
    return (success) ? SUCCESS : ERROR_UPDATE;
}
