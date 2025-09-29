#include "persistency_manager.hpp"
#include "persistency_storagehandler.hpp"

// /** \name WriteToDatabase
//   *
//   * \param[in] database     shortName path of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface
//   * \param[in] key          Key to write
//   * \param[in] value        Value to write
//   *
//   * \return Application exit status
//   */

int StorageHandler::WriteToDatabase( const ara::core::String& database,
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
// int StorageHandler::UpdateSparePartNumber(const ara::core::String& database, const ara::core::String& sparePartNumber) {
//     ara::core::InstanceSpecifier instSpec(database);
//     auto kvsh = ara::per::OpenKeyValueStorage(instSpec);

//     if (!kvsh.HasValue()) {
//         std::cout << "Error: OpenKeyValueStorage failed for " << database << std::endl;
//         return EXIT_FAILURE;
//     }

//     auto kvs = std::move(kvsh.Value());

//     // The key for sparePartNumber is "sparePartNumber" as defined in the HADL.
//     ara::core::String key = "sparePartNumber";

//     auto result = kvs->SetValue<ara::core::String>(key, sparePartNumber);
//     if (!result) {
//         std::cout << "Error: SetValue<String> failed for key " << key << std::endl;
//         return EXIT_FAILURE;
//     }

//     if (!kvs->SyncToStorage()) {
//         std::cout << "Error: SyncToStorage failed" << std::endl;
//         return EXIT_FAILURE;
//     }

//     std::cout << "Successfully updated sparePartNumber to: " << sparePartNumber << std::endl;
//     return EXIT_SUCCESS;
// }


void StorageHandler::WriteToFile( const ara::core::StringView shortName, const ara::core::StringView filename, const ara::core::StringView message, const ara::per::OpenMode mode )
{

   std::cout << "WRITE TO FILE STARTS:" << filename << std::endl;
   std::cout << "==========================="<< std::endl;

   auto fsres = ara::per::OpenFileStorage( ara::core::InstanceSpecifier( shortName ) );
   if ( fsres.HasValue() )
   {
      std::cout << "Opened file storage"<< std::endl;
      ara::per::SharedHandle<ara::per::FileStorage> fsh = fsres.Value();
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

bool StorageHandler::ReadFromDatabase(const ara::core::StringView database, ara::core::StringView key, ara::core::String& outValue)
{
    bool successful = true;
    std::cout << " READ FROM DB STARTS " << std::endl;
    std::cout << "===========================" << std::endl;
    ara::core::InstanceSpecifier instSpec(database);
    auto kvsh = ara::per::OpenKeyValueStorage(instSpec);
    if (kvsh.HasValue())
    {
        auto kvs = std::move(kvsh.Value());
        auto result = kvs->GetValue<ara::core::String>(key);
        if (result.HasValue())
        {
            outValue = result.Value();
            std::cout << "The stored value for the key: " << key.data() << " is: " << outValue.data() << std::endl;
        }
        else
        {
            std::cout << " GetValue failure " << std::endl;
            successful = false;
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
