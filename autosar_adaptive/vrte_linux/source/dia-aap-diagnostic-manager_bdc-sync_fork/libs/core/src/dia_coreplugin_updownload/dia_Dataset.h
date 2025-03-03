/*!
 * \file
 *
 * \brief      Class dia_Dataset manages one single data set (load, store, CRC calculation, ...)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_DATASET__
#define __INCLUDED_DIA_DATASET__

#include <dia_core.h>
#include <vector>

namespace dia {

namespace updownload {

constexpr uint16_t DIA_C_U16_DATASET_CFG_DOWNLOADABLE          = 0x0001U;
constexpr uint16_t DIA_C_U16_DATASET_CFG_UPLOADABLE            = 0x0002U;
constexpr uint16_t DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE        = 0x0003U;
constexpr uint16_t DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN = 0x0004U;
constexpr uint16_t DIA_C_U16_DATASET_CFG_NO_CRC_CHECK          = 0x0008U;
constexpr uint16_t DIA_C_U16_DATASET_CFG_VARIABLE_LENGTH       = 0x0010U;

//constexpr uint16_t DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER       =      0;

/**
 * \struct  dia_DatasetConfig
 *
 * \brief   This structure provide configuration data for a dia_Dataset object
 *
 * \ingroup diaCoreAppFrw
 */

struct DatasetConfig
{
   DatasetConfig( const std::string& name, uint32_t startAddr, uint32_t endAddr, uint32_t length, uint16_t settingsMask, uint32_t propID, uint32_t itc )
      : mName( name ),
        mAddrStart( startAddr ),
        mAddrEnd( endAddr ),
        mSizeInBytes( length ),
        mSettings( settingsMask ),
        mPropID( propID ),
        mITC( itc )
   {
   }

   //! name of the data set
   std::string mName;
   //! logical memory start address
   uint32_t    mAddrStart;
   //! logical memory end address
   uint32_t    mAddrEnd;
   //! size of the data set in bytes. In case that the dataset might have a variable length this is the maximum size
   uint32_t    mSizeInBytes;
   //! bit mask with settings for the data set
   uint16_t    mSettings;
   //! config manager property ID
   uint32_t    mPropID;
   //! ITC associated with this data set
   uint32_t    mITC;
};

/**
 * \class   dia_Dataset
 *
 * \brief   This class manages one single data set (load, store, CRC calculation, ...)
 *
 *          This class knows how to convert the logical address into a physical address. In this
 *          case the physical address is represented by a datapool (accessed via PDD).
 *
 * \ingroup diaCoreAppFrw
 */

class Dataset
   : public virtual ukernel::Object
{
//   friend class dia_UTDataset;
//   friend class dia_UTDataset_constructor_Test;
//   friend class dia_UTDataset_constructor_withConfigObj_Test;

   // DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR(Dataset);

public:

   /**
    * \brief      class constructor
    *
    *             class constructor with name, service identifier and 1 byte
    *             data identifier
    *
    * \param[in]  name        name of the data set
    * \param[in]  startAddr   logical start address of the data set
    * \param[in]  length      size of the data set in bytes
    * \param[in]  propID      byte stream property that represents the datapool element used to
    *                         read/write the data
    *
    * \return     none
    *
    * \todo       replace param propID with a param vector, because other information like the
    *             number of programming attempts need to be stored as well.
    */

   Dataset( const std::string& name, uint32_t startAddr, uint32_t length, uint32_t propID /*, std::shared_ptr<UpDownloadStrategy> pStrategy*/ );

   /**
    * \brief      class constructor
    *
    *             class constructor that uses the given configuration object to setup the internal
    *             attributes
    *
    * \param[in]  dia_DatasetConfig    configuration object
    *
    * \return     none
    */

   Dataset( const DatasetConfig& cfgObj /*, std::shared_ptr<UpDownloadStrategy> pStrategy*/ );

   /**
    * \brief      class destructor
    *
    * \param[in]  dia_DatasetConfig    configuration object
    *
    * \return     none
    */

   ~Dataset() override;

   /**
    * \brief      Return the name of the data set
    *
    * \return     std::string name of the data set
    */

   virtual const std::string& getName( void ) const;

   /**
    * \brief      Return the logical start address of the data set
    *
    * \return     uint32_t    logical start address of the data set
    */

   virtual uint32_t getLogicalAddressStart( void ) const;

   /**
    * \brief      Return the logical end address of the data set
    *
    * \return     uint32_t    logical end address of the data set
    */

   virtual uint32_t getLogicalAddressEnd( void ) const;

   /**
    * \brief      Return the size of the data set in bytes
    *
    * \return     uint16_t    size
    */

   virtual uint32_t getSize( void ) const;

   /**
    * \brief      Adjust the settings bitmask for the dataset
    *
    *             Currently the following bits in the bit mask are defined:
    *
    *                0x0001 - DIA_C_U16_DATASET_CFG_DOWNLOADABLE
    *                0x0002 - DIA_C_U16_DATASET_CFG_UPLOADABLE
    *
    * \param[in]  newSettings settings mask
    *
    * \return     tDiaResult  return code (DIA_SUCCESS in case of success)
    */

   virtual tDiaResult adjustSettings( uint16_t newSettings );

   /**
    * \brief      Return the settings bitmask of the dataset
    *
    *             Currently the following bits in the bit mask are defined:
    *
    *                0x0001 - DIA_C_U16_DATASET_CFG_DOWNLOADABLE
    *                0x0002 - DIA_C_U16_DATASET_CFG_UPLOADABLE
    *
    * \return     uint16_t        settings mask
    */

   virtual uint16_t getSettings( void ) const;

   //! increment the value of the programming attempt counter
   virtual void incrProgrammingAttemptCounter( void );

   //! clear the value of the programming attempt counter
   virtual void clearProgrammingAttemptCounter( void );

   //! assign the given value to the programming attempt counter
   virtual void setProgrammingAttemptCounter( uint16_t value );

   //! return the value of the programming attempt counter
   virtual uint16_t getProgrammingAttemptCounter( void ) const;

   //! check if dataset is not in sync with data stored in NVM
   virtual bool isDirty( void ) const
   {
      return mIsDirty;
   }

   //! check if dataset was loaded from NVM
   virtual bool isLoaded( void ) const
   {
      return mIsLoaded;
   }

   //! check if the dataset is downloadable
   virtual bool isDownloadable( void ) const;

   //! check if the dataset is uploadable
   virtual bool isUploadable( void ) const;

   //! check if the dataset might have a variable length
   virtual bool hasVariableLength( void ) const;

   //! return the data stored in the dataset item
   virtual const uint8_t* getDataTransferred( void ) const
   {
      return mpByteBufferDownload;
   }

   //! return the data stored in the dataset item
   virtual const uint8_t* getData( void ) const
   {
      return mpByteBuffer;
   }

   //! return the data stored in the dataset item
   virtual tDiaResult getData( uint8_t data[], uint32_t length );

   //! return the data stored in the dataset item
   virtual tDiaResult getData( uint8_t data[], uint32_t length, uint32_t startByte, uint32_t stopByte );

   //! return the data stored in the dataset item
   virtual tDiaResult getData( uint32_t* value, uint32_t startByte, uint8_t startBit, uint32_t stopByte, uint8_t stopBit );

   //! return the data stored in the dataset item
   virtual tDiaResult getData( uint8_t* value, uint32_t startByte, uint8_t startBit, uint32_t stopByte, uint8_t stopBit );

   //! set the data of the dataset item
   virtual tDiaResult setData( const uint8_t data[], uint32_t length, bool autoSync = false );

   //! set the data of the dataset item
   virtual tDiaResult sync( void );

   virtual uint32_t getITC( void ) const
   {
      return mITC;
   }

   //! prepare the dataset for starting a new download
   virtual tDiaResult initializeDataDownload( void );

   //! finalize the download of dataset data
   virtual tDiaResult finalizeDataDownload( void );

   //! check a received data block
   virtual tDiaResult checkTransferredDownloadData( uint16_t bsn, uint8_t data[], uint32_t length );

   //! data download of a block of data
   virtual tDiaResult downloadData( uint16_t bsn, uint8_t data[], uint32_t length );

   //! check if a data transfer for this dataset is currently active
   virtual bool isDataTransferActive( void ) const;

   //! check if the data download is complete. will return false in case that no data transfer is currently active
   virtual bool isDataTransferComplete( void ) const;

   //! pointer to the byte buffer that keeps the downloaded data
   virtual uint16_t getNumOfBytesReceived( void ) const
   {
      return mNumOfBytesReceived;
   }

   //! prepare the dataset for starting a new upload
   virtual tDiaResult initializeDataUpload( void );

   //! finalize the upload of dataset data
   virtual tDiaResult finalizeDataUpload( void );

   //! check a received data block
   virtual tDiaResult checkTransferredUploadData( uint16_t bsn );

   //! data transfer of a block of data
   virtual tDiaResult uploadData( uint16_t bsn, std::vector<uint8_t>& data );

   virtual bool isCrcOK( void );

   //! check if last bsn is requested again
   virtual bool isRetransmission( uint16_t bsn );

   virtual uint32_t getRequestedSize( void ) const
   {
      return mSizeInBytesRequested;
   }

   virtual void setRequestedSize( uint32_t reqSize )
   {
      mSizeInBytesRequested = reqSize;
   }

protected:
   //! deprecated default constructor
   Dataset( void ) = delete;

   //! load the data associated with this dataset from NVM
   virtual tDiaResult load( void );

   //! store the data associated with this dataset to NVM
   virtual tDiaResult store( void );

   //! store the data associated with this dataset to NVM
   virtual tDiaResult store( uint32_t length );

   //! calculate the hash value
   virtual tDiaResult calcCRC( void );

   virtual tDiaResult validateRange( uint32_t length, uint32_t startByte, uint32_t stopByte, uint32_t* pRange = 0 );

protected:
   //! name for this data download set
   std::string mName;
   //! logical start address of data download set
   uint32_t mStartAddr;
   //! length of the data download set in bytes
   uint32_t mSizeInBytes;
   //! requested size for the current ongoing up-/download
   uint32_t mSizeInBytesRequested;
   //! bit mask with settings for the data set
   uint16_t mSettingsBitmask;
   //! ID of the associated config manager property
   uint32_t mPropID;
   //! hash value
   uint32_t mCRC;
   //! dirty flag (indicates that the associated data is not in sync with the data stored in persistent memory)
   bool mIsDirty;
   //! loaded flag (indicates that the data was loaded from persistent memory
   bool mIsLoaded;
   //! counter of programming attempts
   uint16_t mProgAttempts;
   //! pointer to the byte buffer
   uint8_t* mpByteBuffer = nullptr;
   //! associated ITC
   uint32_t mITC;

   //! block sequence number
   uint16_t mBSN;

   //! flag to indicate that a data transfer is in progress
   bool mIsDataTransferActive;
   //! flag to indicate that a data transfer is in progress
   bool mIsDataTransferComplete;

   //
   // download related attributes
   //

   //! pointer to the byte buffer that keeps the downloaded data
   uint8_t* mpByteBufferDownload = nullptr;
   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mWritePosition;
   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mNumOfBytesReceived;

   //
   // upload related attributes
   //

   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mReadPosition;
   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mNumOfBytesTransmitted;
   //vector to store the buffer contents that keeps the downloaded data
   std::vector<uint8_t> mVec;

//   std::shared_ptr<UpDownloadStrategy> mpStrategy;
};

} // namespace updownload

} // namespace dia
#endif /* __INCLUDED_DIA_DATASET__ */
