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
} CL_ARGUMENTS_t;
typedef CL_ARGUMENTS_t* CL_ARGUMENTS_pt; //!< pointer to CL_ARGUMENTS_t type

//! Argument enumeration
typedef enum ARG_e
{
    UNKNOWN_ARG = 0,    //!< Unknown
    FLASH,          //!< Do firmware flash
    HELP,               //!< Help request
    TEST,           //!< Do test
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
const CL_ARGUMENTS_t defaultargs =
{
    "/app/sample/S83_Sample/S83E04_Module/gnss_sample/gnss_fw/JU_EXT_105_LB_PMP_DCDC.7801fead9dedc6108d9d1f607c8eaa93.bin",                  //BinaryFileName
    "",                  //FlashDefFileName
    "",         //FisFileName
    "/dev/ttyS1",       //ComPort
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
};

//! known arguments and according identifier
static ARG_ASSOC_t knownArgs[] =
{
    {"--update",    FLASH          },
    {"--test",      TEST           },
    {"--help",      HELP           },
};

void Usage(void)
{
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("NAME\n");
        MESSAGE_PLAIN("     - BOSCH gnss firmware update and test tool\n");
        MESSAGE_PLAIN("     - based on u-blox GNSS receiver firmware update tool v%s\n", PRODUCTVERSTR);
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("DESCRIPTION\n");
        MESSAGE_PLAIN("    Perform flash firmware update of u-blox GNSS receivers (u-blox D9740).\n");
        MESSAGE_PLAIN("    The tool can be also used to do loop test of polling gnss version of 1 Hz frequency. \n");
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("SYNOPSIS\n");
        MESSAGE_PLAIN("    [--help] [--flash] [--test]\n");
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("EXIT STATUS\n");
        MESSAGE_PLAIN("    0 on success\n");
        MESSAGE_PLAIN("    1 if invalid arguments provided\n");
        MESSAGE_PLAIN("    2 if update failed\n");
        MESSAGE_PLAIN("\n");
        MESSAGE_PLAIN("OPTIONS\n");
        MESSAGE_PLAIN("    --help       display help\n");
        MESSAGE_PLAIN("    --update      do gnss firmware flash.\n");
        MESSAGE_PLAIN("    --test       do gnss version poll test\n");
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
            else if (option == FLASH)
            {
                MESSAGE_PLAIN("Will do flash soon...\n");
                ret |= (0x1 << 0);
            }
            else if (option == TEST)
            {
                MESSAGE_PLAIN("Will do test soon...\n");
                ret |= (0x1 << 1);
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
    CL_ARGUMENTS_t clArgs;
    BOOL success = FALSE;
    char retry = 3;
    int ret;

    memcpy(&clArgs, (void*)&defaultargs, sizeof(clArgs));

    ret = ParseArguments(argc, (const char * const*) argv);
    if(ret & 0x1)
    {
        printf("----------CMD line arguments-----------\n"                                                          );
        printf("Image file:        %s\n", clArgs.BinaryFileName                                                     );
        printf("Flash:             %s\n", (strlen(clArgs.FlashDefFileName)?clArgs.FlashDefFileName:"<compiled-in>") );
        printf("Fis:               %s\n", clArgs.FisFileName                                                        );
        printf("Port:              %s\n", clArgs.ComPort                                                            );
        printf("Baudrates:         %u/%u/%u\n", clArgs.Baudrate, clArgs.BaudrateSafe, clArgs.BaudrateUpd            );
        printf("Safeboot:          %i\n", clArgs.DoSafeBoot                                                         );
        printf("Reset:             %i\n", clArgs.DoReset                                                            );
        printf("AutoBaud:          %i\n", clArgs.Autobaud                                                           );
        printf("Verbose:           %i\n", clArgs.Verbose                                                            );
        printf("Erase all:         %i\n", clArgs.EraseWholeFlash                                                    );
        printf("Erase only:        %i\n", clArgs.EraseOnly                                                          );
        printf("Training sequence: %i\n", clArgs.TrainingSequence                                                   );
        printf("Chip erase:        %i\n", clArgs.chipErase                                                          );
        printf("Merging FIS:       %i\n", clArgs.noFisMerging                                                       );
        printf("Update RAM:        %u\n", clArgs.updateRam                                                          );
        printf("Use USB alt:       %i\n", clArgs.usbAltMode);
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
                clArgs.fisOnly);

                printf("[%s]Firmware Update retry %d %s\n", LOG_TAG_GNSS, retry, (success) ? "SUCCESS\n" :"FAILED\n");
                if (success)
                {
                    break;
                }
        } while(retry > 0 && retry--);

        if(success)
            printf("[%s]Firmware Update Success!\n", LOG_TAG_GNSS);
        else
            printf("[%s]Firmware Update Failed!\n", LOG_TAG_GNSS);
    }

    if(ret & 0x2)
    {
        printf("Port: %s\n", clArgs.ComPort);
        success = DoPollVersion(clArgs.ComPort);
        printf("DoPollVersion exit\n");
    }

    // indicate the outcome of the firmware update process
    return (success) ? SUCCESS : ERROR_UPDATE;
}