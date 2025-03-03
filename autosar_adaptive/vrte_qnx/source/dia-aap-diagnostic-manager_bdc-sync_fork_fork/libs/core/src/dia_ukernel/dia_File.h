/*!
 * \file
 *
 * \brief      File handle class
 *
 * \details    Handle file action
 *             \todo: re-write when C++17 is available
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FILE_H_INCLUDED
#define DIA_UCORE_FILE_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

typedef unsigned short dia_FileMode;

// Hint: The following constexpr values are all in octal system by intention. Therefore they begin with a '0'
constexpr dia_FileMode DIA_C_FILE_MODE_USER_RWX { 0000700U };        /* RWX mask for owner */
constexpr dia_FileMode DIA_C_FILE_MODE_USER_RW { 0000600U };         /* RW  mask for owner */
constexpr dia_FileMode DIA_C_FILE_MODE_USER_R { 0000400U };          /* R for owner */
constexpr dia_FileMode DIA_C_FILE_MODE_USER_W { 0000200U };          /* W for owner */
constexpr dia_FileMode DIA_C_FILE_MODE_USER_X { 0000100U };          /* X for owner */

constexpr dia_FileMode DIA_C_FILE_MODE_GROUP_RWX { 0000070U };       /* RWX mask for group */
constexpr dia_FileMode DIA_C_FILE_MODE_GROUP_RW { 0000060U };        /* RW  mask for group */
constexpr dia_FileMode DIA_C_FILE_MODE_GROUP_R { 0000040U };         /* R for group */
constexpr dia_FileMode DIA_C_FILE_MODE_GROUP_W { 0000020U };         /* W for group */
constexpr dia_FileMode DIA_C_FILE_MODE_GROUP_X { 0000010U };         /* X for group */

constexpr dia_FileMode DIA_C_FILE_MODE_OTHER_RWX { 0000007U };       /* RWX mask for other */
constexpr dia_FileMode DIA_C_FILE_MODE_OTHER_R { 0000004U };         /* R for other */
constexpr dia_FileMode DIA_C_FILE_MODE_OTHER_W { 0000002U };         /* W for other */
constexpr dia_FileMode DIA_C_FILE_MODE_OTHER_X { 0000001U };         /* X for other */

class File
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( File );

   //! default class constructor not available
   File() = delete;

   //! class constructor. expects file name with full path
   File( char const* f_fileWithPath_p );

   //! class constructor. expects file name with full path
   File( std::string const f_fileWithPath );

   //! class destructor
   virtual ~File() noexcept;

   //! File exists?
   virtual bool doesExist() const;

   //! File open operation
   virtual tDiaResult open( const char* f_options_p );

   //! File close operation
   virtual tDiaResult close();

   //! File create operation
   virtual tDiaResult create();

   //! File delete operation
   virtual tDiaResult remove();

   //! Get file name
   virtual const char* getFileName() const
   {
      return m_filePathName.c_str();
   }

   //! Get directory name
   virtual std::string const &getDirName() const
   {
      return m_pathName;
   }

   //! Get filename without path-porition
   virtual std::string getFileNameWithoutPath() const
   {
      return m_fileBaseName + m_fileExtName;
   }

   //! Get file-name without path and extension
   virtual std::string const &getBaseName() const
   {
         return m_fileBaseName;
   }

      //! Get file-name without path and extension
   virtual std::string const &getExtension() const
   {
         return m_fileExtName;
   }
   
   //! File getline operation
   virtual tDiaResult getLine( std::string& f_line );

   //! File getline operation
   virtual tDiaResult getLine( char* f_buffer_p, int32_t f_bufferSize, uint32_t* f_lenReadStr_p );

   //! File writeline operation
   virtual tDiaResult writeLine( char const* f_line_p );

   //! File raw-read operation
   virtual tDiaResult rawRead( uint8_t* f_data_p, size_t* f_dataLength_p );

   //! File raw-read operation
   virtual tDiaResult rawRead( std::vector<uint8_t>& f_data );

   //! File write line operation
   //!
   //! \param[in] f_data_p -- Data which will be written to the file
   //! \param[in/out] f_dataLength_p -- Used as input for how many data elements should be written, as output the number of written data elements
   //!
   //! \return tDiaResult
   //!
   virtual tDiaResult rawWrite( uint8_t const* const f_data_p, size_t* const f_dataLength_p );

   //! File eof operation
   virtual bool endOfFile();

   //! set group ID
   virtual tDiaResult setGroupByID( uint32_t f_groupID );

   //! set group ID via group name
   virtual tDiaResult setGroupByName( const char* f_groupName_p );

   //! set group ID via group name
   virtual tDiaResult changeMode( dia_FileMode f_fileMode );

   //! get size of file in bytes
   virtual uint32_t getSize();

   //! Chunk we want to read of specific size from *this* large text file.
   //!
   //! \param[in] f_iposStart -- Start position in file
   //! \param[in] f_iposEnd   -- End position (character at f_iposEnd will not be included in the result string f_data_p)
   //! \param[in] f_data_p    -- Data within start and end position
   //!
   //! \retval DIA_SUCCESS -- if everything works
   //! \retval DIA_FAILED  -- if position is out of range
   virtual tDiaResult readChunkData( int32_t const f_iposStart, int32_t const f_iposEnd, std::string& f_data_p );

   virtual bool isOpen()
   {
      return nullptr != m_fd;
   }

   static bool readFile( char const* f_name_p, std::vector<uint8_t>& f_data );
   static bool writeFile( char const* f_name_p, std::string const& f_data );
   static bool writeFile( char const* f_name_p, std::vector<uint8_t> const& f_data );
   static bool writeFile( char const* f_name_p, uint8_t const* f_data_p, size_t f_numBytes );

private:
   //! Split FileNamePath string into Path, Name and Extension.
   void processName();


protected:
   // \todo Clarify why the file buffer size has the magic number of (5U * 1000U)
   static constexpr size_t s_fileBufferSize = ( 5U * 1000U );

   //! file descriptor
   std::FILE* m_fd { nullptr };

private:
   std::string const m_filePathName;   //!< Name of the file inclusive path, e.g. "/var/opt/bosch/my/file/varinfo.json"
   std::string       m_pathName;       //!< Path to the file, e.g.                "/var/opt/bosch/my/file/"
   std::string       m_fileBaseName;   //!< Name of the file, e.g.                "varinfo"
   std::string       m_fileExtName;    //!< Name of the file, e.g.                ".json"
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FILE_H_INCLUDED
