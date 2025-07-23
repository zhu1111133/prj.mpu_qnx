//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


#ifndef RB_DM_COMMON_LOGGER_H_
#define RB_DM_COMMON_LOGGER_H_

#include <string>
#include <sstream>
#include <stdio.h>

// todo(tve5cob): This shall be replaced by the actual logger from the "Logging and Tracing Cluster" (when available)
//                As current, this would serve as the one-place solution for the DM logging purposes.
//                To know more on usage and limitations : refer "TestLogger.h"


/**
 * @class
 * description here..
 */
class Logger
{
 public:

	enum LOGLEVEL
	{
		INFO,  //Info (Default)
		DBG,   //Debug
		WARN,  //Warning
		ERROR, //Error
		FATAL  //Fatal
	};

	/**
	 * description here..
	 * @param loglevel log-level
	 * @param tag short tag (specifies components etc.)
	 */
	template <typename... Rest>
	static void Log(const LOGLEVEL logLevel, const std::string& tag, Rest&... mssg)
	{
		std::string logMssg = LogMssg(std::forward<Rest>(mssg)...);

		logMssg.erase(0, logMssg.find_first_not_of(' '));       //prefix-spaces trimmed
		logMssg.erase(logMssg.find_last_not_of(' ')+1);         //suffix-spaces trimmed

		if(logMssg.empty())
		{
			return; // no message to log
		}

		std::string logMssgT = TagLogMssg(tag, logMssg);

		std::string logLevelMssg;
		switch(logLevel)
		{
		case DBG:
			logLevelMssg = "DEBUG";
			break;

		case WARN:
			logLevelMssg = "WARN";
			break;

		case ERROR:
			logLevelMssg = "ERROR";
			break;

		case FATAL:
			logLevelMssg = "FATAL";
			break;

		default:
			logLevelMssg = "INFO";
			break;
		}

		/**
		 * NOTE - iostream is not loaded before the dl-init, and hence can cause crash at lib-start
		 *        Therefore replaced with the "C-printf".
		 */
//		std::cout << "|" << logLevelMssg
//				  << "|" << COMPONENT
//				  << "|" << logMssg << std::endl;
		printf("| %s | %s  \n", logLevelMssg.c_str(),
				                logMssgT.c_str());
	}


 private:
    /**
     * Constructor
     */
    Logger();

    template<typename First, typename ...Rest>
    static std::string LogMssg(First && first, Rest && ...rest)
    {
    	std::stringstream  ss;
    	ss << std::forward<First>(first);

    	std::string logMssgStr;
    	logMssgStr += ss.str();
    	logMssgStr += " ";
    	logMssgStr += LogMssg(std::forward<Rest>(rest)...);
    	return logMssgStr;
    }

    static std::string LogMssg()
    {
    	return "";
    }

    static std::string TagLogMssg(const std::string &tag, std::string &mssg)
    {
        if(tag.empty())
        {
            return mssg;
        }

        std::string logMssgStr;
        logMssgStr += tag;
        logMssgStr += " | ";
        logMssgStr += mssg;
        return logMssgStr;
    }

};


#endif  // RB_DM_COMMON_LOGGER_H_
