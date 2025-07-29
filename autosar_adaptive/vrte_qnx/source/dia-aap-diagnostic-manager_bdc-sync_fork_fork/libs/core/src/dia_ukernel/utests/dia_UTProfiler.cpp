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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Profiler.h>
#include <dia_File.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <unistd.h>


using namespace ::testing;

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class ProfilerAdapter
   : public Profiler
{
public:
   static Ringbuffer<std::shared_ptr<MeteringPoint>> const& get_s_measurementRep()
   {
      return Profiler::s_measurementRep;
   }

   static std::map<UID, std::shared_ptr<FitnessFunction>> const& get_s_fitnessFunctionRepo()
   {
      return Profiler::s_fitnessFunctionRepo;
   }

   static std::map<UID, std::list<std::shared_ptr<FitnessParameterListener>>> const& get_s_listenersRepo()
   {
      return Profiler::s_listenersRepo;
   }

   static void set_s_listenersRepo( std::shared_ptr<FitnessParameterListener> f_listener_sp, UID f_uid )
   {
      Profiler::s_listenersRepo[f_uid].push_back( f_listener_sp );
   }

private:
};

// ------------------------------------------------------------------------------------------------

class UTProfiler
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Profiler::activate();
   }

   void TearDown() override
   {
      Profiler::deactivate();
   }

protected:
};

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_activate_deactivate )
{
   Profiler::deactivate();
   ASSERT_FALSE( Profiler::isActivated() );

   Profiler::activate();
   EXPECT_TRUE( Profiler::isActivated() );
}

// ------------------------------------------------------------------------------------------------

/*
 * Take care to adapt this test if you add or change the amount of
 * fitnessFunctions in initializeFitnessFunctions().
 */
// TODO: A test case should not need to be adapted when a new fitness function is added. Instead the test case should use dummy fitness functions and listeners
// Hard to maintain this test case when the system evolves.
TEST_F( UTProfiler, test_initializeFitnessFunctions )
{
   Profiler::reset();

   auto const& fitnessFunctionRep { ProfilerAdapter::get_s_fitnessFunctionRepo() };
   auto const& listeners { ProfilerAdapter::get_s_listenersRepo() };

   EXPECT_EQ( 0U, fitnessFunctionRep.size() );
   EXPECT_EQ( 0U, listeners.size() );

   Profiler::initializeFitnessFunctions();

   EXPECT_EQ( 3U, fitnessFunctionRep.size() );
   EXPECT_EQ( 20U, listeners.size() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_createMeteringPoint )
{
   auto const& meteringPointRep { ProfilerAdapter::get_s_measurementRep() };
   size_t      numOfMeasurements { meteringPointRep.getNbofElems() };

   DIA_METERING_POINT( METERPT_APP_ENTER, "UnitTest" );
   EXPECT_EQ( ( numOfMeasurements + 1U ), meteringPointRep.getNbofElems() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_createFitnessReportCsvFile )
{
   // delete file if it already exists
   std::shared_ptr<File> file_sp { std::make_shared<File>( "/tmp/rb_dm_profiler.csv" ) };

   ASSERT_NE( nullptr, file_sp );

   file_sp->remove();
   ASSERT_FALSE( file_sp->doesExist() );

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
   ASSERT_TRUE( file_sp->doesExist() );

   ASSERT_EQ( DIA_SUCCESS, file_sp->open( "r" ) );

   std::vector<uint8_t> data;

   ASSERT_EQ( DIA_SUCCESS, file_sp->rawRead( data ) );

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

   ASSERT_EQ( DIA_SUCCESS, file_sp->close() );
}

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_createMeteringPoint_case_1 )
{
   auto const& meteringPointRep { ProfilerAdapter::get_s_measurementRep() };
   size_t      numOfMeasurements { meteringPointRep.getNbofElems() };

   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_SENDMSG, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_RXINDICATION, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_DOIP_MSG_RECEIVED, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   Profiler::createMeteringPoint( METERPT_HANDLE_DOIP_MSG_SENT, "UnitTest" );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_createMeteringPoint_withData )
{
   std::vector<uint8_t> data { 0U, 1U, 2U };
   auto const&          meteringPointRep { ProfilerAdapter::get_s_measurementRep() };
   size_t               numOfMeasurements { meteringPointRep.getNbofElems() };

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_SENDMSG, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_RXINDICATION, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_DOIP_MSG_RECEIVED, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_DOIP_MSG_SENT, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );

   DIA_METERING_POINT_WITH_DATA( METERPT_APP_ENTER, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_createMeteringPoint_withData_nullListener )
{
   ProfilerAdapter::set_s_listenersRepo( nullptr, METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE );
   std::vector<uint8_t> data { 0U };
   auto const&          meteringPointRep { ProfilerAdapter::get_s_measurementRep() };
   size_t               numOfMeasurements { meteringPointRep.getNbofElems() };

   DIA_METERING_POINT_WITH_DATA( METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE, data );
   EXPECT_EQ( ( ++numOfMeasurements ), meteringPointRep.getNbofElems() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_registerFitnessFunction_nullptr )
{
   Profiler::registerFitnessFunction( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTProfiler, test_registerFitnessParameterListener_nullptr )
{
   std::vector<UID> uidVec {};

   Profiler::registerFitnessParameterListener( nullptr, uidVec );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
