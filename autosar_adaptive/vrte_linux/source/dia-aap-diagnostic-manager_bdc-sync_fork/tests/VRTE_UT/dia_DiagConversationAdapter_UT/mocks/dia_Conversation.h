/*!
 * \file    dia_Conversation.h
 *
 * \class   Conversation
 *
 * \brief   This is a fake Conversation class for testing purposes
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_DIA_CONVERSATION_H_
#define TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_DIA_CONVERSATION_H_

namespace dia {
namespace engine {
class Conversation {
public:
	Conversation(const std::string&)
	{
	}

	virtual ~Conversation()
	{
	}
	void setActivityStatus(bool){};
};

class ConversationSessionListener {
public:
	ConversationSessionListener(const std::string&)
	{
	}

	virtual ~ConversationSessionListener()
	{
	}

};

}



}

#endif /* TEST_VRTE_UT_DIA_DIAGCONVERSATIONADAPTER_UT_MOCKS_DIA_CONVERSATION_H_ */
