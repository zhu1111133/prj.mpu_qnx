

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

/// @file         examples/linux/test_httpserver.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wswitch-enum"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wstack-protector"
#pragma GCC diagnostic ignored "-Wstrict-overflow"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wfloat-conversion"
#pragma GCC diagnostic ignored "-Wsign-compare"

#include "Poco/Net/HTTPServer.h"
#include "Poco/Net/HTTPRequest.h"
#include "Poco/Net/HTTPRequestHandler.h"
#include "Poco/Net/HTTPRequestHandlerFactory.h"
#include "Poco/Net/HTTPServerParams.h"
#include "Poco/Net/HTTPServerRequest.h"
#include "Poco/Net/HTTPServerResponse.h"
#include "Poco/Net/HTTPServerParams.h"
#include "Poco/Net/ServerSocket.h"
#include "Poco/Util/ServerApplication.h"
#include "Poco/URI.h"
#include "Poco/JSON/JSON.h"
#include "Poco/JSON/Array.h"
#include "Poco/JSON/Parser.h"
#include "Poco/JSON/ParseHandler.h"
#include "Poco/Dynamic/Var.h"
#include "Poco/DynamicStruct.h"

#pragma GCC diagnostic pop

#include <iostream>
#include <thread>
#include <chrono>

using Poco::Net::ServerSocket;
using Poco::Net::HTTPRequestHandler;
using Poco::Net::HTTPRequestHandlerFactory;
using Poco::Net::NameValueCollection;
using Poco::Net::MessageHeader;
using Poco::Net::HTTPServer;
using Poco::Net::HTTPRequest;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;
using Poco::Net::HTTPServerParams;
using Poco::Util::ServerApplication;
using Poco::Util::Application;
using Poco::URI;

using Poco::JSON::Object;
using Poco::JSON::Array;
using Poco::JSON::ParseHandler;
using Poco::JSON::Parser;
using Poco::Dynamic::Var;
using Poco::DynamicStruct;

using namespace std;

class GetRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:

	void handleRequest(Poco::Net::HTTPServerRequest& request,
					   Poco::Net::HTTPServerResponse& response)
	{
		URI uri{"http://" + request.getHost() + request.getURI()};

		std::cout << "[GET Request] uri.getPath " << uri.getPath() << std::endl;
		URI::QueryParameters parameters =  uri.getQueryParameters();
		for(auto item: parameters)
		{
			std::cout << "parameters: " << item.first << " " <<item.second << std::endl;
		}
		// GET /ready
		if (uri.getPath() == std::string("/ready"))
		{
			handleReadyRequest(request,response);
		}
		// GET /ecuupgraderesult?dev={name}
		else if (uri.getPath() == std::string("/ecuupgraderesult"))
		{
			handleResultRequest(request,response);
		}
		// GET /upgradeprogressget?dev={name}
		else if (uri.getPath() == std::string("/upgradeprogressget"))
		{
			handleProgressRequest(request,response);
		}
		// GET /upgraderesultget?dev={name}
		else if (uri.getPath() == std::string("/upgraderesultget"))
		{
			handleResultRequest(request,response);
		}
		// GET /currentslotget?dev={name}
		else if (uri.getPath() == std::string("/currentslotget"))
		{
			handleCurrentSlotRequest(request,response);
		}
		// GET /didread?dev={device_name}
		else if (uri.getPath() == std::string("/didread"))
		{
			handleGetInfoRequest(request,response);
		}
		else
		{
			response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_NOT_FOUND);
			const char * data = "Not find.\n";
			response.sendBuffer(data, strlen(data));
		}

	}
private:
	void handleReadyRequest(Poco::Net::HTTPServerRequest& request,
					   Poco::Net::HTTPServerResponse& response)
	{
		bool ready = true;
		if (ready)
		{
			response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		}
		else
		{
			response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);
		}
		const char * data = "OK.\n";
		response.sendBuffer(data, strlen(data));

	}

	void handleGetInfoRequest(Poco::Net::HTTPServerRequest& request,
							Poco::Net::HTTPServerResponse& response)
	{
		bool ready = true;
		if (ready)
		{
			response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		}
		else
		{
			response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);
		}
        Object newObj;
        newObj.set("adcc_blv", "XC-CT-Chery_FBL_M_Rel8.0");
        newObj.set("adcc_hv", "0.0.2");
        newObj.set("adcc_partnum", "702000045AA");
        newObj.set("adcc_sn", "10_702000045AA_11_1ME_12_");
        newObj.set("adcc_supplier", "1ME");
        newObj.set("adcc_sv", "00.00.00");
        newObj.set("did_value", "702000045AA");

        std::stringstream os;
        newObj.stringify(os);

        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
        response.sendBuffer(os.str().c_str(), os.str().length());
	}

	void handleProgressRequest(Poco::Net::HTTPServerRequest& request,
							  Poco::Net::HTTPServerResponse& response)
	{

		// construct json
		Object newObj;
		newObj.set("progress", "60");
		newObj.set("request_id", "20");
		newObj.set("response_id", "30");
		newObj.set("function_id", "40");
		newObj.set("sw_did", "50");

		std::stringstream os;
		newObj.stringify(os);

		response.setChunkedTransferEncoding(false);
		response.setContentType("application/json");
		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		response.sendBuffer(os.str().c_str(), os.str().length());
	}


	void handleResultRequest(Poco::Net::HTTPServerRequest& request,
							  Poco::Net::HTTPServerResponse& response)
	{

		// construct json
		Object newObj;
		newObj.set("request_id", "40");
		newObj.set("response_id", "50");
		newObj.set("function_id", "60");
		newObj.set("sw_did", "70");
		newObj.set("result", "0");
		newObj.set("notify", 1);

		std::stringstream os;
		newObj.stringify(os);

		response.setChunkedTransferEncoding(false);
		response.setContentType("application/json");
		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		response.sendBuffer(os.str().c_str(), os.str().length());
	}

	void handleCurrentSlotRequest(Poco::Net::HTTPServerRequest& request,
							  Poco::Net::HTTPServerResponse& response)
	{

		// construct json
		Object newObj;
		newObj.set("current_slot", "A");

		std::stringstream os;
		newObj.stringify(os);

		response.setChunkedTransferEncoding(false);
		response.setContentType("application/json");
		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		response.sendBuffer(os.str().c_str(), os.str().length());
	}
};

class PostRequestHandler : public Poco::Net::HTTPRequestHandler
{
public:

	void handleRequest(Poco::Net::HTTPServerRequest &request,
					   Poco::Net::HTTPServerResponse &response)
	{
		// POST /ecuupgrade?dev={name}

		// POST /ecuupgradefinish
		URI uri{"http://" + request.getHost() + request.getURI()};
		std::cout << "[POST Request] uri.getPath " << uri.getPath() << std::endl;
		URI::QueryParameters parameters = uri.getQueryParameters();
		for (auto& item : parameters) {
			std::cout << "parameters: " << item.first << " " << item.second << std::endl;
		}

		if (uri.getPath() == std::string("/ecuupgrade")) {
			handleFinishRequest(request, response);
		}
		else if (uri.getPath() == std::string("/sectionslotchange"))
		{
			handleSectionSlotChangeRequest(request, response);
		}
		else if (uri.getPath() == std::string("/reboot"))
		{
			handleRebootRequest(request, response);
		}
		else if (uri.getPath() == std::string("/notifyresult"))
		{
			handleNotifyResult(request, response);
		}
		else {
			response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
			const char *data = "Ok.\n";
			response.sendBuffer(data, strlen(data));
		}
	}

private:
	void handleFinishRequest(Poco::Net::HTTPServerRequest &request,
							 Poco::Net::HTTPServerResponse &response)
	{
		std::string buff(std::istreambuf_iterator<char>(request.stream()), {});
		Parser parser;
		Var result = parser.parse(buff);
		//获取对象的类型并解析
		if (result.type() == typeid(Object::Ptr)) {
			Object::Ptr object_ptr = result.extract<Object::Ptr>();

			Array::Ptr event = object_ptr->getArray("event");
			if(event)
			{
				std::string str = event->get(0).extract<std::string>();
				std::cout << str << std::endl;
			}

//			//转成对应的动态结构体来进行访问
//			DynamicStruct ds = *object_ptr;
//			if (ds.contains("event") && ds["event"].isArray()) {
////				std::string name = ds["event"];
////				std::cout << ds["event"] << std::endl;
//			}
		}
		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		const char *data = "Ok.\n";
		response.sendBuffer(data, strlen(data));
	}

	void handleSectionSlotChangeRequest(Poco::Net::HTTPServerRequest &request,
							 Poco::Net::HTTPServerResponse &response)
	{
		std::string buff(std::istreambuf_iterator<char>(request.stream()), {});
		Parser parser;
		Var result = parser.parse(buff);
		//获取对象的类型并解析
		if (result.type() == typeid(Object::Ptr)) {
			Object::Ptr object_ptr = result.extract<Object::Ptr>();

			Array::Ptr event = object_ptr->getArray("event");
			if(event)
			{
				std::string str = event->get(0).extract<std::string>();
				std::cout << str << std::endl;
			}

//			//转成对应的动态结构体来进行访问
//			DynamicStruct ds = *object_ptr;
//			if (ds.contains("event") && ds["event"].isArray()) {
////				std::string name = ds["event"];
////				std::cout << ds["event"] << std::endl;
//			}
		}

		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		const char *data = "Ok.\n";
		response.sendBuffer(data, strlen(data));
	}

	void handleRebootRequest(Poco::Net::HTTPServerRequest &request,
							 Poco::Net::HTTPServerResponse &response)
	{
		std::string buff(std::istreambuf_iterator<char>(request.stream()), {});
		Parser parser;
		Var result = parser.parse(buff);
		//获取对象的类型并解析
		if (result.type() == typeid(Object::Ptr)) {
			Object::Ptr object_ptr = result.extract<Object::Ptr>();

			Array::Ptr event = object_ptr->getArray("event");
			if(event)
			{
				std::string str = event->get(0).extract<std::string>();
				std::cout << str << std::endl;
			}

//			//转成对应的动态结构体来进行访问
//			DynamicStruct ds = *object_ptr;
//			if (ds.contains("event") && ds["event"].isArray()) {
////				std::string name = ds["event"];
////				std::cout << ds["event"] << std::endl;
//			}
		}

		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		const char *data = "Ok.\n";
		response.sendBuffer(data, strlen(data));
	}

	void handleNotifyResult(Poco::Net::HTTPServerRequest &request,
							 Poco::Net::HTTPServerResponse &response)
	{
		std::string buff(std::istreambuf_iterator<char>(request.stream()), {});
		Parser parser;
		Var result = parser.parse(buff);
		//获取对象的类型并解析
		if (result.type() == typeid(Object::Ptr)) {
			Object::Ptr object_ptr = result.extract<Object::Ptr>();

			Array::Ptr event = object_ptr->getArray("event");
			if(event)
			{
				std::string str = event->get(0).extract<std::string>();
				std::cout << str << std::endl;
			}

//			//转成对应的动态结构体来进行访问
//			DynamicStruct ds = *object_ptr;
//			if (ds.contains("event") && ds["event"].isArray()) {
////				std::string name = ds["event"];
////				std::cout << ds["event"] << std::endl;
//			}
		}

		response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
		const char *data = "Ok.\n";
		response.sendBuffer(data, strlen(data));
	}
};


class RequestHandlerFactory :public HTTPRequestHandlerFactory
{
public:

	HTTPRequestHandler* createRequestHandler(const HTTPServerRequest& request)
	{

		if (request.getMethod() == HTTPRequest::HTTP_POST) {
			return new PostRequestHandler;
		}
		return new GetRequestHandler;
	}
};


class Myapp :public ServerApplication
{
protected:
	int main(const std::vector<std::string>& args)
	{
                string add {"127.0.0.1:20003"};
                if (args.size() == 1)
                {
                        add = args[0];
                }

		Poco::Net::SocketAddress address(add);

		Poco::Net::ServerSocket server(address);  // NOTE: The address is given here

		HTTPServer HSer(new RequestHandlerFactory, server, new HTTPServerParams);// ServerSocket是匿名对象

		std::cout << "listen :" << add << std::endl;

		HSer.start();//启动http服务器
		waitForTerminationRequest();//
		std::cout << "关闭" << std::endl;
		HSer.stop();
		return Application::EXIT_OK;
	}

};
int main(int argc, char** argv)
{
	Myapp app;
	return app.run(argc, argv);
}