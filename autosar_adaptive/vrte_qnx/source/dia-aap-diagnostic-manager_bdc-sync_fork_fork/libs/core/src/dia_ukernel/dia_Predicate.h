/*!
 * \file
 *
 * \brief      Base Class for Predicate
 *
 * \details    This class provides the basic framework for predicates. Later, certain functions can be
 *             activated by means of these predicates as soon as a predicate is fulfilled.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_PREDICATE_H_INCLUDED
#define DIA_UCORE_PREDICATE_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_utilities.h"

// 3rd library headers

// C++ standard library headers



//-----------------------------------------------------------------------------

namespace dia {

namespace ukernel {

class Predicate
{
protected:
   //! class constructor (can only be used by subclasses)
   //!
   //! \param[in] f_CID -- ClassID
   //! \param[in] f_Name -- Name of the Class used to generate a UID from
   Predicate( CLASSID f_CID, std::string f_Name );

   //! class constructor (can only be used by subclasses)
   //!
   //! \param[in] f_CID -- ClassID
   //! \param[in] f_UID -- Class UID
   Predicate( CLASSID f_CID, UID f_UID );

   //! class constructor (can only be used by subclasses)
   //!
   //! \param[in] f_CID -- ClassID
   Predicate( CLASSID f_CID );

   //! deprecated default class constructor
   Predicate() = delete;

   //! copy constructor
   Predicate( const Predicate& f_Obj ) = default;

   //! assignment operator
   //!
   //! \param[in] f_Obj -- Predicate used to assign values
   Predicate& operator =( const Predicate& f_Obj );

public:
   //! destructor
   virtual ~Predicate() = default;

   //! return the identifier
   UID getUID() const
   {
      return m_UID;
   }

   //! return the class identifier
   CLASSID getClassID() const
   {
      return m_ClassID;
   }

   //! check if the predicate is matched
   virtual tDiaResult match() = 0;

   //! check preconditions (return true if preconditions are fulfilled)
   virtual bool checkPreConditions()
   {
      return true;
   }

   //! check if the predicate is marked as matched
   virtual bool isMatched() const
   {
      return m_IsMatched;
   }

   //! observer pattern
   virtual void update( std::vector<uint32_t> const& f_Args ) = 0;

   //! prototype pattern
   virtual Predicate* clone() = 0;

protected:

   //! Set UID of the predicate
   //!
   //! \param[in] f_UID -- new UID for this Predicate
   void setUID( dia::UID f_UID )
   {
      m_UID = f_UID;
   }

   //! Set CLASSID of the predicate
   //!
   //! \param[in] f_ClassID -- new CLASSID for this Predicate
   void setClassID( dia::CLASSID f_ClassID )
   {
      m_ClassID = f_ClassID;
   }

   //! Set Matched state for the Predicate
   //!
   //! \param[in] f_matched -- Predicate matched.
   void setMatched( bool f_matched )
   {
      m_IsMatched = f_matched;
   }

private:
   //! unique identifier for this predicate
   UID m_UID;
   //! identifier that identifies the class of predicates this object belongs to
   CLASSID m_ClassID;
   //! flag to indicate if the predicate is matched
   bool m_IsMatched;
};

#define DIA_DECL_PREDICATE_CLASS( className )                                                          \
public:                                                                                                \
   static dia::CLASSID getClassIdentifier() { return dia::ukernel::getHashCodeFromString( className ); \
   }                                                                                                   \
   static const char* getClassName() { return className; }

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_PREDICATE_H_INCLUDED
