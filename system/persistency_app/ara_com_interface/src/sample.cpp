// Copyright (c) 2025 ETAS Ltd.
// This software release is preview software and not a released  product
// version. It is provided to you for evaluation and testing purposes.
// You are hereby granted a non-transferable, non-sublicenseable,
// temporary right to use the preview software release for the
// aforementioned purpose only. You are prohibited from using the
// results generated during evaluation and/or testing in applications
// without the benefit of your own quality assurance testing, and are
// likewise barred from forwarding the said resultsto third parties for
// applications. In the event that you deploy the preview software for
// testing a series production product, you shall be responsible to
// verify the results with the use of series products in each case and
// with suitable scope.
// You are prohibited from distributing, modifying and/or adapting,
// reverse assembling or reverse compiling the preview software,  or to
// translate it by any other means. You are only entitled to make copies
// of the preview software as may be required for reasonable and
// sufficient evaluation and/or testing.
// ETAS shall retain all rights and title in the preview software and
// documentation (including but not limited to copyright, patents,
// trademarks and other intellectual property rights).
// You have consented to provide ETAS with feedback regarding the use of
// preview software, in particular with respect to new features in a
// manner suitably clear and comprehensible to ETAS.
// THIS PREVIEW SOFTWARE IS PROVIDED "AS IS" WITHOUT ANY EXPRESS OR
// IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
// IN NO EVENT SHALL ETAS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
// ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
// TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
// THE USE OF THIS PREVIEW SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
// OF SUCH DAMAGE, EXCEPT AS EXPRESSLY REQUIRED BY MANDATORY LAW.

/************************************************************************************************************************
**                        Includes
************************************************************************************************************************/
#include "common.h"
#include "SampleSkeleton.h"


/************************************************************************************************************************
**                        Global Definitions
************************************************************************************************************************/
// Include implementation specific Header-Files, for instance
ara::log::Logger& PublisherLog = ara::log::CreateLogger("PUB", "Publisher Log");

// Define Instance Specifier
const ara::core::String SERVICE_INSTANCE_SPECIFIER = "Publisher/Publisher_RootSwComponent/PPort";

// signal handling
std::atomic<bool> g_tx_killswitch{false};

// memory safety
std::mutex skeMutex;

/************************************************************************************************************************
**                        Function Definitions
************************************************************************************************************************/
// Signal Handler
static void sigHandler(int f_sig)
{
    std::ignore = f_sig;
    // caught SIGINT or SIGTERM, now exit gracefully
    g_tx_killswitch = true;
}

namespace publisher
{
// Event-Specific Implementation
// Function to process the sending data
template<typename T>
void SendData(ara::com::SkeletonEvent<T>& event, const T& data)
{
   auto allocate_result = event.Allocate();
   auto l_topic = std::move(allocate_result).Value();
   *l_topic = data;
   event.Send( std::move( l_topic ) );
}

// Create data for DataMessage
void createPayload(DataMessage& data)
{
   for (uint16_t i = 0; i < data.Data.size(); ++i)
   {
      data.Data[i] = i;
   }
}

// Create data for DataMessageStr
void createPayload(DataMessageStr& strData)
{
   strData.Data = "This is a string data";
}

// Field-Specific Implementation
// Definition of field data as global variable
FieldDataPacket field_data = {FIELD_DATA};

// Getter Implementation
ara::core::Future<FieldDataPacket> getterSample()
{
	std::lock_guard<std::mutex> lock(skeMutex);
    // Implement what you want to do when the Field Getter is called, for instance
    PublisherLog.LogInfo() << "[Publisher] Field Getter is called, returned value: " << field_data.MsgValue;
    ara::core::Promise<FieldDataPacket> promise;
    promise.set_value(field_data);
    return promise.get_future();
}

// Setter Implementation
ara::core::Future<FieldDataPacket> setterSample(const FieldDataPacket& dataToBeSet)
{
	std::lock_guard<std::mutex> lock(skeMutex);
    // Implement what you want to do when the Field Getter is called
    PublisherLog.LogInfo() << "[Publisher] Field Setter is called with value: " << dataToBeSet.MsgValue;
    field_data = dataToBeSet;
    ara::core::Promise<FieldDataPacket> promise;
    promise.set_value(field_data);
    return promise.get_future();
}

// Transmit function used to correct type
void TransmitFunc()
{
   ara::core::InstanceSpecifier l_instanceSpec(SERVICE_INSTANCE_SPECIFIER);
   std::unique_ptr<SampleSkeleton> l_skeleton = std::make_unique<SampleSkeleton>(l_instanceSpec, PublisherLog);

   // Registration of the Getter- and Setter-Function and the field data to be updated
   auto ret1 = l_skeleton->FieldIO.RegisterGetHandler(getterSample);
   auto ret2 = l_skeleton->FieldIO.RegisterSetHandler(setterSample);

   if (!ret1.HasValue())
   {
      ara::core::ErrorCode ec = ret1.Error();
      PublisherLog.LogError() << "[Publisher] Failed to register Getter Field Handlers" << ec.Message();
      return;
   }
   else if (!ret2.HasValue())
   {
      ara::core::ErrorCode ec = ret2.Error();
      PublisherLog.LogError() << "[Publisher] Failed to register Setter Field Handlers" << ec.Message();
      return;
   }

   l_skeleton->FieldIO.Update(field_data);

   PublisherLog.LogInfo() << "[Publisher] PublisherSkeleton - OfferService";
   auto ret = l_skeleton->OfferService();
   if(!ret.HasValue())
   {
      ara::core::ErrorCode ec = ret.Error();
      PublisherLog.LogInfo() << "[Publisher] PublisherSkeleton - OfferService failed" << ec.Message();
      return;
   }

   // report running state to EXM
   ara::exec::ExecutionClient exeClient;
   ret = exeClient.ReportExecutionState(ara::exec::ExecutionState::kRunning);
   if(!ret.HasValue())
   {
      ara::core::ErrorCode ec = ret.Error();
      PublisherLog.LogError() << "[Publisher] Failed to report running state to EXM!" << ec.Message();
      return;
   }

   while(false == g_tx_killswitch)
   {
		   // Update and send data for events
		   DataMessage someData;
		   DataMessageStr strData;
		   createPayload(someData);
		   createPayload(strData);

		   PublisherLog.LogInfo() << "[Event] PublisherSkeleton - Sending event" ;
		   SendData<DataMessage>(l_skeleton->DataPublisher1, someData);
		   SendData<DataMessageStr>(l_skeleton->DataPublisher2, strData);
		   std::this_thread::sleep_for( std::chrono::milliseconds( 1000u ) );

		   // Update and send data for field
		   PublisherLog.LogInfo() << "[Field] PublisherSkeleton - updating field" ;
		   field_data.MsgValue = FIELD_DATA;
		   l_skeleton->FieldIO.Update(field_data);
		   std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
   }

   // Stop Offer the ServiceInstance
   l_skeleton->StopOfferService();
   l_skeleton.reset();
}
} // namespace publisher

// Main-Function Implementation
int main()
{
   // Signal handling
   struct sigaction act;
   sigemptyset( &act.sa_mask );
   act.sa_handler = sigHandler;
   act.sa_flags   = 0;

   if ( -1 == sigaction( SIGINT, &act, NULL ) )
   {
      PublisherLog.LogError() << "[Publisher] Calling sigaction() failed" ;
      exit( EXIT_FAILURE );
   }

   if ( -1 == sigaction( SIGTERM, &act, NULL ) )
   {
      PublisherLog.LogError() << "[Publisher] Calling sigaction() failed" ;
      exit( EXIT_FAILURE );
   }

   // init platform resource and start the application
   auto ret = ara::core::Initialize();
   if(ret.HasValue())
   {
      publisher::TransmitFunc();
   }
   ret = ara::core::Deinitialize();
   if (ret.HasValue() == false)
   {
	 ara::core::ErrorCode ec = ret.Error();
	 std::cout << "Deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
	 exit( EXIT_FAILURE );
   }

   return ( EXIT_SUCCESS );
}
