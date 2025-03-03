/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "GtestPropertyRecorder.h"

using namespace std;

// GtestValueConstructor implementation
GtestValueConstructor::GtestValueConstructor(GtestPropertyRecorder* propertyRecorder_p)
    : m_gtestPropertyRecorder(propertyRecorder_p)
{ }

GtestValueConstructor::~GtestValueConstructor()
{
    m_gtestPropertyRecorder->ExecRecordProperty(m_gtestReportValue);
}

GtestValueConstructor&
GtestValueConstructor::operator<<(std::ostream& (*__pf)(std::ostream&))
{
    // concept from ostream implementation in QNX compiler - to support std::endl and other such inline functions
    std::stringstream tempGtestReportValue;
    __pf(tempGtestReportValue);
    m_gtestReportValue += tempGtestReportValue.str();
    return *this;
}

// GtestPropertyRecorder implementation
GtestPropertyRecorder::GtestPropertyRecorder() : m_gtestRecordPropertyFnPtr(NULL)
{ }

GtestPropertyRecorder::~GtestPropertyRecorder()
{ }

void
GtestPropertyRecorder::SetGtestRecordPropertyHandle(RecordPropertyFnPtr gtestRecordPropertyFnPtr)
{
    // store the record property api handle
    m_gtestRecordPropertyFnPtr = gtestRecordPropertyFnPtr;
}

GtestValueConstructor
GtestPropertyRecorder::Record(string propertyKey)
{
    // set the key of record property
    m_gtestReportKey = propertyKey;

    return GtestValueConstructor(this);
}

void
GtestPropertyRecorder::ExecRecordProperty(string propertyValue) const
{
    // call the gtest record property handle with key and value
    if (m_gtestRecordPropertyFnPtr != NULL) (*m_gtestRecordPropertyFnPtr)(m_gtestReportKey, propertyValue);
}
