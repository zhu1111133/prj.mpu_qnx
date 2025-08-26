/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_WORK_TRANSACTION_H
#define MOCK_WORK_TRANSACTION_H

#include "utils/work_transaction.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

class MockWorkTransaction
{
public:
    MOCK_METHOD(bool, Start, (), (noexcept));
    MOCK_METHOD(bool, Commit, (), (noexcept));
    MOCK_METHOD(bool, Rollback, (), (noexcept));
    MOCK_METHOD(bool, Flush, (), (const, noexcept));
    MOCK_METHOD(bool, RecoverFailed, (), (const, noexcept));
};

MockWorkTransaction* mockWorkTransactionPtr = nullptr;

namespace utils
{

WorkTransaction::~WorkTransaction()
{ }

WorkTransaction::WorkTransaction(WorkTransaction&& w) noexcept
{
    static_cast<void>(w);
}

WorkTransaction&
WorkTransaction::operator=(WorkTransaction&& w) noexcept
{
    static_cast<void>(w);
    return *this;
}

WorkTransaction::WorkTransaction(const utils::pmr::String&, const utils::pmr::String&) noexcept : m_isTransactionActive(false)
{ }

bool
WorkTransaction::Start() noexcept
{
    return mockWorkTransactionPtr->Start();
}

bool
WorkTransaction::Commit() noexcept
{
    return mockWorkTransactionPtr->Commit();
}

bool
WorkTransaction::Rollback() noexcept
{
    return mockWorkTransactionPtr->Rollback();
}

bool
WorkTransaction::Flush() const noexcept
{
    return mockWorkTransactionPtr->Flush();
}

bool
WorkTransaction::RecoverFailed() const noexcept
{
    return mockWorkTransactionPtr->RecoverFailed();
}

}  // namespace utils

#endif  // MOCK_WORK_TRANSACTION_H
