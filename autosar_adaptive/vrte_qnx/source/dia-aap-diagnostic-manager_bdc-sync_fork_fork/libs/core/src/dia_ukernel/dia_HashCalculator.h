/*!
 * \file
 *
 * \brief
 *
 * \details    Responsibility:
 *             create unique identifiers from string (-> GUIDs). Strings can for example be read from an XML file and a unique identifier can be
 *             generated on demand. This is not possible with enums as enums cannot be extended on demand at run-time
 *
 *             Example:
 *
 *                Hash code generated from GUID {7893E4CA-89F1-4D52-A1DE-660257CE9626} is 0x5f390864
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_HASH_CALCULATOR_H_INCLUDED
#define DIA_UCORE_HASH_CALCULATOR_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

class HashCalculator
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( HashCalculator );

public:
   //! class destructor
   virtual ~HashCalculator() = default;

   //! calculate hash code of string
   virtual uint32_t getHashCode( const std::string& f_string );

protected:
   //! default constructor
   HashCalculator() = default;

private:
   static constexpr uint32_t DIA_C_U32_HASH_CODE_INITIAL { 5381U };
   static constexpr uint32_t DIA_C_U32_HASH_CODE_MAGIC { 33U };
};

HashCalculator* getInstanceOfHashCalculator();
void releaseInstanceOfHashCalculator();

using t_HashCalculatorFP = HashCalculator * ( * ) ();

extern t_HashCalculatorFP getInstanceOfHashCalculatorFP;
extern t_voidFP           releaseInstanceOfHashCalculatorFP;


void setHashCalculatorFunctionPointers
(
   t_HashCalculatorFP getInstanceOfHashCalculator,
   t_voidFP           releaseInstanceOfHashCalculator
);

uint32_t getHashCodeFromString( const std::string& f_string );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_HASH_CALCULATOR_H_INCLUDED
