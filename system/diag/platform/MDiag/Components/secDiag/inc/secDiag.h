#ifndef RB_SEC_DIAG_H
#define RB_SEC_DIAG_H

#include "DiagSecLevel31.h"
#include "DiagSecLevel1.h"
#include "DiagSecLevel6.h"

namespace Diag
{
namespace MDiag
{

class secDiag
{
private:
  std::unique_ptr<DiagSecLevel31> m_DiagSecLevel31;
  std::unique_ptr<DiagSecLevel1> m_DiagSecLevel1;
  std::unique_ptr<DiagSecLevel6> m_DiagSecLevel6;

public:
  secDiag();
  ~secDiag() = default;

  secDiag(const secDiag&) = delete;
  secDiag& operator=(const secDiag&) = delete;

  static secDiag &getInstance();
  void stop();
};

}   // end of namespace MDiag
}   // end of namespace Diag

#endif
