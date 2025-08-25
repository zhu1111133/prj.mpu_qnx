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

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>

#include <chrono>
#include <thread>
#include <cstdlib>
#include <iostream>
#include <stdlib.h>
#include <unistd.h>

using namespace ara::per;

// database and file access short names
const ara::core::String shortNameDB( "DB1_R_PORT" );
const ara::core::String shortNameF( "File_R_Port" );
const ara::core::String shortNameDB2("DB2_R_PORT");


// /** \name WriteToDatabase
//   *
//   * \param[in] database     shortName path of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface
//   * \param[in] key          Key to write
//   * \param[in] value        Value to write
//   *
//   * \return Application exit status
//   */

int WriteToDatabase( const ara::core::String& database,
		             const ara::core::String& key,
					 const ara::core::String& value)
{
	// (1) Create an instance of the ara::core::InstanceSpecifier class
	//     by passing to the constructor the database shortName.
	ara::core::InstanceSpecifier instSpec( database );

	// (2) Create an instance of the ara::per::KeyValueStorage class
	//     using the OpenKeyValueStorage object factory function.
	//     Pass the InstanceSpecifier created above as the only parameter
	//     Remember: It returns an ara::core::Result<SharedHandle<ara::per::KeyValueStorage>>
	//               object but 'auto' makes life easy
	auto kvsh = ara::per::OpenKeyValueStorage( instSpec );
	if ( !kvsh.HasValue() )
	{
	std::cout << "Error: OpenKeyValueStorage" << std::endl;
	return EXIT_FAILURE;
	}

	// Get the Value of the Result returned by the OpenKeyValueStorage object factory function.
	// The Value of the Result is used to access the database through the KeyValueStorage API
	auto kvs = std::move( kvsh.Value() );

	// (3) Clean the database
	//     (using the KeyValueStorage::RemoveAllKeys API)
	//	   Obtain the result (using 'auto'),
	//     check if the result has value using the .HasValue() method and if it does,
	//     output a meaningful message.
	auto r = kvs->RemoveAllKeys();
	if ( !r.HasValue() )
	{
	std::cout << "Error: RemoveAllKeys" << std::endl;
	return EXIT_FAILURE;
	}

	// (4) Write the message to the database as a key-value pair
	//     using the KeyValueStorage::SetValue( key, value ) method.
	//     The method takes two parameters
	//     (a) Key (parameter 'key')
	//     (b) Value (parameter 'value')
	//	   Obtain the result (using 'auto'),
	//     check if the result has value using the .HasValue() method and if it does,
	//     output a meaningful message.
	auto result = kvs->SetValue<ara::core::String>( key, value
	);
	if ( !result )
	{
	std::cout << "Error: SetValue<String>" << std::endl;
	return EXIT_FAILURE;
	}

	// (5) Flush the database to disk
	//     (using the KeyValueStorage::SyncToStorage API)
	//	   Obtain the result (using 'auto'),
	//     check if the result has value using the .HasValue() method and if it does,
	//     output a meaningful message.
	if ( !kvs->SyncToStorage() )
	{
	std::cout << "Error: SyncToStorage" << std::endl;
	return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
int UpdateSparePartNumber(const ara::core::String& database, const ara::core::String& sparePartNumber) {
    ara::core::InstanceSpecifier instSpec(database);
    auto kvsh = ara::per::OpenKeyValueStorage(instSpec);

    if (!kvsh.HasValue()) {
        std::cout << "Error: OpenKeyValueStorage failed for " << database << std::endl;
        return EXIT_FAILURE;
    }

    auto kvs = std::move(kvsh.Value());

    // The key for sparePartNumber is "sparePartNumber" as defined in the HADL.
    ara::core::String key = "sparePartNumber";

    auto result = kvs->SetValue<ara::core::String>(key, sparePartNumber);
    if (!result) {
        std::cout << "Error: SetValue<String> failed for key " << key << std::endl;
        return EXIT_FAILURE;
    }

    if (!kvs->SyncToStorage()) {
        std::cout << "Error: SyncToStorage failed" << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "Successfully updated sparePartNumber to: " << sparePartNumber << std::endl;
    return EXIT_SUCCESS;
}


void WriteToFile( const ara::core::StringView shortName, const ara::core::StringView filename, const ara::core::StringView message, const ara::per::OpenMode mode )
{

   std::cout << "WRITE TO FILE STARTS:" << filename << std::endl;
   std::cout << "==========================="<< std::endl;

   auto fsres = OpenFileStorage( ara::core::InstanceSpecifier( shortName ) );
   if ( fsres.HasValue() )
   {
      std::cout << "Opened file storage"<< std::endl;
      SharedHandle<FileStorage> fsh = fsres.Value();
      auto accessRes                = fsh->OpenFileReadWrite( filename, mode );
      if ( accessRes.HasValue() )
      {
         std::cout << "Writing: '" << message.data() << "' to " << filename.data()<< std::endl;
         auto file_w = std::move( accessRes ).Value();

         // write message
         auto result = file_w->WriteText(message);
         if (result.HasValue() )
         {
        	std::cout << "Write successful, Synchronising files"<< std::endl;

            auto writeResult = file_w->SyncToFile();
            if( writeResult.HasValue() ){
            	std::cout << "Success"<< std::endl;
            }
            else
            {
            	std::cout << "ERROR: synchronising files failed"<< std::endl;
            }
         }
         else
         {
            std::cout << "ERROR: write failed"<< std::endl;
         }
      }
      else
      {
         std::cout << "ERROR: Could not access the file"<< std::endl;
      }
   }
   else
   {
      std::cout << "ERROR: Could not OpenFileStorage using shortName " << std::string( shortName.data(), shortName.size() )<< std::endl;
   }
   std::cout << "==========================="<< std::endl;
   std::cout << "WRITE TO FILE ENDS:" << filename<< std::endl;
}

bool ReadFromDatabase( const ara::core::StringView database, ara::core::StringView key )
{
   bool successful( true );
   std::cout << " READ FROM DB STARTS " << std::endl;
   std::cout << "===========================" << std::endl;
  // InstanceSpecifier instSpec( database );
   ara::core::InstanceSpecifier instSpec(database);
   auto kvsh = OpenKeyValueStorage( instSpec );
   if ( kvsh.HasValue() )
   {
      auto kvs = std::move( kvsh.Value() );

      auto result = kvs->GetValue<ara::core::String>( key );
      if ( result.HasValue() )
      {
		std::cout << "The stored value for the key: " << key.data() << " is: " << result.Value().data() << std::endl;
      }
      else
      {
		 std::cout << " GetValue failure " << std::endl;
      }
   }
   else
   {
	  std::cout << " ERROR: Could not OpenKeyValueStorage" << std::endl;


      successful = false;
	}
	std::cout << " READ FROM DB ENDS" << std::endl;
	return successful;
}


int main(int argc, char *argv[])
{
	int result = EXIT_FAILURE;
	int result2= EXIT_FAILURE;

	if ( ara::core::Initialize() )
{
		ara::exec::ExecutionClient exeClient;

		// Inform Execution Management that application is now running
		auto reportState = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );
	//	if ( reportState )
		{
			std::this_thread::sleep_for( std::chrono::milliseconds( 1000 ) );
			result = WriteToDatabase( shortNameDB, "test_key", "Hello This is persistency app" );
			
			if (ReadFromDatabase( shortNameDB, "test_key" ))
			{
				printf("ReadFromDatabase: successful\n");
			}
			result2= UpdateSparePartNumber(shortNameDB2, "702000381AA");
			WriteToFile( shortNameF, ara::core::StringView("FileStorageTestFile"), "Hello World", OpenMode::kTruncate );

		}

		while (1)
		{
			printf("persistency_manager: Process is running...\n");
			sleep(5); // Prints status every 5 seconds
		}

		if ( !ara::core::Deinitialize() )
		{
			result = EXIT_FAILURE;
		}
	}

	return( result );
}
