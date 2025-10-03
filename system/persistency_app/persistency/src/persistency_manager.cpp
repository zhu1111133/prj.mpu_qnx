// Copyright (c) 2024 ETAS Ltd.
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

#include <chrono>
#include <thread>
#include <cstdlib>
#include <iostream>
#include <stdlib.h>
#include <unistd.h>
#include <ara/core/instance_specifier.h>
#include "ara/core/initialization.h"
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include "persistency_manager.hpp"
#include "persistency_skelton.hpp"
#include "vrte/com/vehicleinfoservice_if_skeleton.h"
using namespace ara::per;

// database and file access short names
const ara::core::String shortNameDB( "DB1_R_PORT" );
const ara::core::String shortNameF( "File_R_Port" );
const ara::core::String shortNameDB2("DB2_R_PORT");

int main()
{
	int result = EXIT_FAILURE;
	int result2= EXIT_FAILURE;
	pdm::PersistencyManager manager;

	if ( ara::core::Initialize() )
{
		ara::exec::ExecutionClient exeClient;

		// Inform Execution Management that application is now running
		auto reportState = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );
		if ( reportState )
		{
            ara::core::String outValue;
            bool result = manager.ReadFromDatabase(shortNameDB2, "spare_part_number", outValue);

            if (result)
            {
                // Publish the vehicle information to client
                uint8_t sparePartNumberValue = static_cast<uint8_t>(std::stoi(outValue.c_str()));
                manager.GetPublisher().vehicleInfoSkeleton.sparePartNumber.Update(sparePartNumberValue);
            }
		}
        //for clienr write rquest
		// manager.GetPublisher().vehicleInfoSkeleton.sparePartNumber.SetHandler([&manager](uint8_t newValue) {
        //manager.WriteToDatabase(shortNameDB2, "spare_part_number", std::to_string(newValue));
};

		while (1)
		{
			printf("persistency_manager: Process is running...\n");
			sleep(5); // Prints status every 5 seconds
		}

		if ( !ara::core::Deinitialize() )
		{
			result = EXIT_FAILURE;
		}
	

	return( result );
}
