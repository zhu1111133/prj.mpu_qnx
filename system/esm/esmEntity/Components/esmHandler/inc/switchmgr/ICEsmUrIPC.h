/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#ifndef ICESM_SERVER_IF_H
#define ICESM_SERVER_IF_H


class ICEsmServer
{
public:
    ~ICEsmServer() = default;

    virtual void onRegister(void *ref, uint8_t) = 0;
};
#endif

