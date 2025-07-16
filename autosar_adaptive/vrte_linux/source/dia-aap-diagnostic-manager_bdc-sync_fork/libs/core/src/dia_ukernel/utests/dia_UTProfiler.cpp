/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <unistd.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_Profiler.h>
#include <dia_File.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class ProfilerAdapter
   : public Profiler
{
public:
   static dia_Ringbuffer<std::shared_ptr<MeteringPoint>> const& get_m_measurementRep()
   {
      return Profiler::m_measurementRep;
   }

   static std::map<UID, std::shared_ptr<FitnessFunction>> const& get_m_FitnessFunctionRepository()
   {
      return Profiler::m_FitnessFunctionRepository;
   }

   static std::map<UID, std::list<std::shared_ptr<FitnessParameterListener>>> const& get_m_Listeners()
   {
      return Profiler::m_Listeners;
   }

private:
};

//-----------------------------------------------------------------------------

class UTProfiler
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Profiler::activate();
   };
   void TearDown() override
   {
      Profiler::deactivate();
   };

protected:
};

//-----------------------------------------------------------------------------

TEST_F( UTProfiler, test_set_get_GenerateFitnessReportOnShutdown )
{
   // initialize variable with false
   Profiler::setGenerateFitnessReportOnShutdown( false );
   ASSERT_FALSE( Profiler::getGenerateFitnessReportOnShutdown() );

   // check set to true
   Profiler::setGenerateFitnessReportOnShutdown( true );
   EXPECT_TRUE( Profiler::getGenerateFitnessReportOnShutdown() );

   // check set to false
   Profiler::setGenerateFitnessReportOnShutdown( false );
   EXPECT_FALSE( Profiler::getGenerateFitnessReportOnShutdown() );
}

//-----------------------------------------------------------------------------

TEST_F( UTProfiler, test_activate_deactivate )
{
   Profiler::deactivate();
   ASSERT_FALSE( Profiler::isActivated() );

   Profiler::activate();
   EXPECT_TRUE( Profiler::isActivated() );
}

//-----------------------------------------------------------------------------

/*
 * Take care to adapt this test if you add or change the amount of
 * fitnessFunctions in initializeFitnessFunctions().
 */
TEST_F( UTProfiler, test_initializeFitnessFunctions )
{
   auto const& fitnessFunctionRep { ProfilerAdapter::get_m_FitnessFunctionRepository() };
   auto const& listeners { ProfilerAdapter::get_m_Listeners() };

   EXPECT_EQ( 0U, fitnessFunctionRep.size() );
   EXPECT_EQ( 0U, listeners.size() );

   Profiler::initializeFitnessFunctions();

   EXPECT_EQ( 3U, fitnessFunctionRep.size() );
   EXPECT_EQ( 20U, listeners.size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTProfiler, test_createMeteringPoint )
{
   auto const& meteringPointRep { ProfilerAdapter::get_m_measurementRep() };

   EXPECT_EQ( 0U, meteringPointRep.getNbofElems() );
   DIA_METERING_POINT( METERPT_APP_ENTER, "UnitTest" );
   EXPECT_EQ( 1U, meteringPointRep.getNbofElems() );
}

//-----------------------------------------------------------------------------

TEST_F( UTProfiler, test_createFitnessReportCsvFile )
{
   // delete file if it already exists
   std::shared_ptr<File> file { std::make_shared<File>( "/tmp/rb_dm_profiler.csv" ) };

   ASSERT_NE( nullptr, file );

   file->remove();
   ASSERT_FALSE( file->doesExist() );

   Profiler::initializeFitnessFunctions();
   DIA_METERING_POINT( METERPT_APP_ENTER, "DiagnosticManager" );
   DIA_METERING_POINT( METERPT_APP_RUNNING, "DiagnosticManager" );
   DIA_METERING_POINT( METERPT_APP_SHUTDOWN, "DiagnosticManager" );
   DIA_METERING_POINT( METERPT_APP_EXIT, "DiagnosticManager" );

   DIA_METERING_POINT( METERPT_PLUGIN_SETUP_ENTER, "DummyPlugin" );
   DIA_METERING_POINT( METERPT_PLUGIN_SETUP_EXIT, "DummyPlugin" );
   DIA_METERING_POINT( METERPT_PLUGIN_SHUTDOWN_ENTER, "DummyPlugin" );
   DIA_METERING_POINT( METERPT_PLUGIN_SHUTDOWN_EXIT, "DummyPlugin" );

   DIA_METERING_POINT( METERPT_LOAD_CONFIG_ENTER, "DummyParser" );
   DIA_METERING_POINT( METERPT_LOAD_CONFIG_EXIT, "DummyParser" );

   Profiler::createFitnessReportCsvFile();

   // check file
   ASSERT_TRUE( file->doesExist() );

   ASSERT_EQ( DIA_SUCCESS, file->open( "r" ) );

   std::vector<uint8_t> data;

   ASSERT_EQ( DIA_SUCCESS, file->rawRead( data ) );

   std::string contentString( data.begin(), data.end() );

   // search for some keywords if they exist in fitness report file
   EXPECT_TRUE( contentString.find( "Name;ElapsedCpuTime_ms;ElapsedSystemTime_ms;residentSet_kb;vmUsage_kb;Phase;Type" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "DiagnosticManager" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "DummyPlugin" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "DummyParser" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "Startup" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "Shutdown" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "Application" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "Plugin" ) != std::string::npos );
   EXPECT_TRUE( contentString.find( "Parser" ) != std::string::npos );

   ASSERT_EQ( DIA_SUCCESS, file->close() );
}

//-----------------------------------------------------------------------------

/*
 * Only for coverage. Content of trace can be seen in the log.
 * No automatic check possible.
 */
TEST_F( UTProfiler, test_traceMeasurementRepository )
{
   Profiler::initializeFitnessFunctions();
   DIA_METERING_POINT( METERPT_APP_ENTER, "UnitTest" );
   DIA_METERING_POINT( METERPT_APP_RUNNING, "UnitTest" );

   Profiler::traceMeasurementRep();
}

TEST_F( UTProfiler, test_createMeteringPoint_case_1 )
{
   auto const& meteringPointRep { ProfilerAdapter::get_m_measurementRep() };

   EXPECT_EQ( 13U, meteringPointRep.getNbofElems() );
   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE, "UnitTest" );
   EXPECT_EQ( 14U, meteringPointRep.getNbofElems() );
}

} // namespace ukernel

} // namespace dia
