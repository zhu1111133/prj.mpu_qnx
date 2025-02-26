/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef GTEST_PROPERTY_RECORDER_H
#define GTEST_PROPERTY_RECORDER_H

#include <sstream>
#include <string>

// forward declaration
class GtestValueConstructor;

// The class GtestPropertyRecorder is a utility helper which used to invoke the gtest record property api
//      static void RecordProperty(const std::string& key, const std::string& value);
// Usage: <GtestPropertyRecorder instance>.Record("PropertyKey") << PropertyValue
// this class enables such that the value of any type is converted to std::string via insertion operator

// fn pointer definition to record property gtest api. This is a static member function
typedef void (*RecordPropertyFnPtr)(const std::string&, const std::string&);

class GtestPropertyRecorder
{
    friend class GtestValueConstructor;

private:
    std::string m_gtestReportKey;
    RecordPropertyFnPtr m_gtestRecordPropertyFnPtr;

    void
    ExecRecordProperty(std::string propertyValue) const;

public:
    GtestPropertyRecorder();
    virtual ~GtestPropertyRecorder();

    void
    SetGtestRecordPropertyHandle(RecordPropertyFnPtr gtestRecordPropertyFnPtr);

    GtestValueConstructor
    Record(std::string propertyKey);
};

// The class GtestValueConstructor is used by GtestPropertyRecorder to create the PropertyValue
// Any type which supports overloaded insertion operator for ostream shall be supported by this class
class GtestValueConstructor
{
public:
    GtestValueConstructor(GtestPropertyRecorder* propertyRecorder_p);
    ~GtestValueConstructor();

    GtestValueConstructor&
    operator<<(std::ostream& (*__pf)(std::ostream&));

    template <typename T>
    GtestValueConstructor&
    operator<<(T arg)
    {
        // The templated friend function definition has to be in header file
        // This is provided as a library which is used by others and all the uses cases are
        // automatically enumerated here, otherwise cause linker error
        std::stringstream tempGtestReportValue;
        tempGtestReportValue << arg;
        m_gtestReportValue += tempGtestReportValue.str();
        return *this;
    }

private:
    std::string m_gtestReportValue;
    GtestPropertyRecorder* m_gtestPropertyRecorder;
};

#endif  // GTEST_PROPERTY_RECORDER_H
