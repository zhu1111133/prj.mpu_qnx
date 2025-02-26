/*!
 * \file
 *
 * \brief      Directory handling
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FILE_DIR_H_INCLUDED
#define DIA_UCORE_FILE_DIR_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

enum dia_enFilePermission : uint8_t
{
   DIA_EN_FILE_PERMISSION_UNKNOWN = 0,
   DIA_EN_FILE_PERMISSION_READ_ONLY,
   DIA_EN_FILE_PERMISSION_READ_AND_WRITE,
   DIA_EN_FILE_PERMISSION_WRITE_ONLY,
   DIA_EN_FILE_PERMISSION_COUNT
};

class FileDir
{
public:
   FileDir() = delete;

   FileDir( std::string const f_name, dia_enFilePermission f_permissions = DIA_EN_FILE_PERMISSION_READ_AND_WRITE );

   FileDir( const char* f_name_p, dia_enFilePermission f_permissions = DIA_EN_FILE_PERMISSION_READ_AND_WRITE );

   virtual ~FileDir() noexcept = default;

   //! create the directory with the given pathname and the given permissions
   virtual tDiaResult create();

   //! delete the directory with all contained files
   //!
   //! \return DIA_SUCCESS if remove was successful, otherwise DIA_E_DIR_DELETE_FAILED.
   virtual tDiaResult remove();

   //! check if a directory with the given pathname already exists
   virtual bool doesExist() const;

   //! Get file name
   virtual const char* getDirName() const
   {
      return m_dirName.c_str();
   }

private:

   //! Create directories recursively if they do not exist.
   //!
   //! \param[in] f_path -- String with Path --> create recursive using "/" as delimiter
   //! \param[in] f_mode -- Permission bits, used for creation process
   //!
   //! \return error code from mkdir(...) call
   //! \note: Not portable, use std::filesystem if we have c++17
   int mkpath( std::string f_path, mode_t f_mode );

   //! name of the directory (full path name)
   std::string const m_dirName;
   //! permissions for this directory
   dia_enFilePermission m_permissions;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FILE_DIR_H_INCLUDED
