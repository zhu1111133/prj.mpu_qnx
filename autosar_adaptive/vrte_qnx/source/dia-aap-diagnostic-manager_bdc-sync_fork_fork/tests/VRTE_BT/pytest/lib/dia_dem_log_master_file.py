# @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

"""
helper for handling of dem.log/master file
"""

import lib.utils as utils
from lib.dia_debug import ScopeTrace

class DemLogMasterFile:
    """
    Class for managing the dem.log/master file.
    On construction of an instance the file will be read into the byte array '__dem_log_master_file'.
    If reading was successful, the boolean '__file_initialized' will be set to True.
    The class supports methods for analysis of the file content.
    """
    # private member variables
    __dem_log_master_file = bytearray()
    __file_initialized = False
    __dem_log_name = "dem.log"

    # Size of the data in bytes
    # minimum information is status (1 Byte), TripCounter (1 Byte), AgingCounter (1 Byte), OccurrenceCounter(1 Byte), m_SnapshotDataRecordNumberIndex (1 Byte) and m_SnapshotDataRecords.size() (8 Bytes)
    __sz_status = 1
    __sz_trip_counter = 1
    __sz_aging_counter = 1
    __sz_occurrence_counter = 1
    __sz_snapshot_index = 1
    __sz_snapshot_data_records_size = 8
    __sz_snapshot_record_number = 1
    __sz_snapshot_data_repo_size = 8
    __sz_snapshot_did = 2
    __sz_snapshot_content_size = 8
    __sz_extended_index = 1
    __sz_extended_data_records_size = 8
    __sz_extended_record_number = 1
    __sz_extended_data_repo_size = 8
    __sz_extended_content_size = 8
    __sz_minimum_extended_information_size = __sz_extended_index + __sz_extended_data_records_size

    __sz_minimum_snapshot_information_size = __sz_status + __sz_trip_counter + __sz_aging_counter + __sz_occurrence_counter +__sz_snapshot_index + __sz_snapshot_data_records_size
    __sz_snapshot_did_content_size = __sz_snapshot_did + __sz_snapshot_content_size
    __sz_minimum_information_size = __sz_minimum_snapshot_information_size + __sz_minimum_extended_information_size

    # constructor
    def __init__(self, f_ssh_client, f_fileName):
      self.__dem_log_name = f_fileName
      self.__ssh_client = f_ssh_client
      self.__read_file()


    #private
    def __read_file(self):
      """
      Load dem.log/master and return its content as bytearray
      """
      if self.file_exists():
         print("file exists.")
         utils.scp_download(self.__ssh_client,
                            f'/opt/vrte/dia-diagnostic-manager/per/var/user_data/{self.__dem_log_name}',
                            '_temp',
                            'master')

         with open('_temp/master', 'rb') as master_file:
            self.__dem_log_master_file = bytearray(master_file.read())
            self.__file_initialized = True

         print( "--------------------------" )
         print( self.get_printable_content() )
         print( "--------------------------" )
         return True

      print("file does not exist.")
      return False


    def __get64Value(self, array, index):
      """
      This function combines the next 8 Bytes array[index:index+8] into a 64 bit value and returns it. If the array is not large enough, 0 is returned.
      """
      if (len(array) < (index + 8)):
         print("ERROR: array is too small")
         assert(False)

         return 0
      else:
         return (array[index] + (array[index+1]<<8) + (array[index+2]<<16)+ (array[index+3]<<24)+ (array[index+4]<<32)+ (array[index+5]<<40)+ (array[index+6]<<48)+ (array[index+7]<<56))


    def __get16Value(self, array, index):
      """
      This function combines the next 2 Bytes array[index:index+1] into a 16 bit value and returns it. If the array is not large enough, 0 is returned.
      """
      if (len(array) < (index + 2)):
         print("ERROR: array is too small")
         assert(False)

         return 0
      else:
         return (array[index] + (array[index+1]<<8))


    #public
    def is_initialized(self):
      return self.__file_initialized


    def get_content(self):
      return self.__dem_log_master_file


    def get_printable_content(self):
      return ' '.join(['{:02x}'.format(x) for x in self.__dem_log_master_file])


    def get_content_len(self):
      return len(self.__dem_log_master_file)


    def file_exists(self):
      """
      Test if dem.log/master file exists.
      """
      ssh_cmd = f'test -e /opt/vrte/dia-diagnostic-manager/per/var/user_data/{self.__dem_log_name}/master && exit 0 || exit 1'
      exit_status, _, _ = utils.exec_ssh_command_blocking(self.__ssh_client, ssh_cmd)
      return exit_status == 0


    def contains_only_cleared_dtc(self, f_expected_number_of_dtc=None):
      """
      This function returns True, if self.__dem_log_master_file only contains cleared DTC information. Otherwise False is returned.
      """
      if self.__file_initialized:
         if f_expected_number_of_dtc is None:
            f_expected_number_of_dtc = self.get_content_len() // self.__sz_minimum_information_size

         # check if the size of the minimum information matches to cleared information
         if (self.get_content_len() != (self.__sz_minimum_information_size * f_expected_number_of_dtc)):
            print("Size of file shows that it does not contain " + str(self.__sz_minimum_information_size * f_expected_number_of_dtc) + "bytes but read " + str(self.get_content_len()) + "bytes")

            return False

         for index in range(0, self.get_content_len(), self.__sz_minimum_information_size):
            if not self.contains_cleared_content_at_index(index):
               print("No cleared content at position " + str(index) )

               return False
         return True
      return False


    def has_same_content(self, f_other_DemLogMasterFile):
      """
      Check if self.__dem_log_master_file and __dem_log_master_file from f_other_DemLogMasterFile
      is the same.
      Returns True if the content is equal, returns False if not or any error occurred.
      """
      if(self.__file_initialized and f_other_DemLogMasterFile.is_initialized()):
         return self.__dem_log_master_file == f_other_DemLogMasterFile.get_content()

      return False


    def contains_cleared_content_at_index(self, index):
      """
      This function returns True, if a cleared DTC entry is found at self.__dem_log_master_file[index:index+__sz_minimum_information_size+1].
      Otherwise False is returned.
      """
      if self.__file_initialized:
         if (self.get_content_len() < index + self.__sz_minimum_information_size):
            print("ERROR: Not enough content" )
            return False
         # status byte needs to be 0x50 (for clearDTC) or 0x60 (for aging threshold reached)
         if ((self.__dem_log_master_file[index] != 0x50) and (self.__dem_log_master_file[index] != 0x60)):
            print("We found status " + str( hex( self.__dem_log_master_file[index] ) ) + " neither 0x50 nor 0x60 at position " + str(index))
            return False
         for index2 in range(3, self.__sz_minimum_information_size):
            if (self.__dem_log_master_file[index+index2] != 0):
               print("At position " + str(index+index2) + " we have value not eq to 0")
               return False
         return True
      print("ERROR: File is not initialized.")
      return False


    def getIntEntryAtIndex(self, index):
        """
        This function returns the entry at position index as integer value
        """
        return int( self.__dem_log_master_file[index] )


    def getIntEntryAtIndexOfRecord(self, position, record_number):
        """
        This function returns the entry at position index as integer value within the record "record_number".
        "record_number" starts from 1 as the first record.
        """
        if self.__file_initialized:
            index = 0
            numberOfEntries = 0

            # minimum information is status (1 Byte), TripCounter (1 Byte), AgingCounter (1 Byte), OccurrenceCounter (1 Byte), m_SnapshotDataRecordNumberIndex (1 Byte), m_SnapshotDataRecords.size() (8 Bytes), m_ExtendedDataRecordNumberIndex (1 Byte) and m_ExtendedDataRecords.size() (8 Bytes)
            # i.e. at least __sz_minimum_information_size Bytes need to be there for a complete entry
            while ((index + self.__sz_minimum_information_size) <= self.get_content_len()):
                numberOfEntries += 1
                print( "Record: " + str( numberOfEntries ) + "; Index: " + str( index ))
                # found the record, then get the value at position in the record
                if (record_number == numberOfEntries):
                    if ((index + position) <= self.get_content_len()):
                        print( "Value at index " + str( position ) + " of record " + str( record_number) + " is " + str( self.__dem_log_master_file[index + position] ) )
                        return int( self.__dem_log_master_file[index + position] )
                    else:
                        print( "ERROR: Parsing error in bytearray. Exceeding memory")
                        return 0

                # search for the record
                if (self.contains_cleared_content_at_index(index)):
                    print( "Entry contains only cleared content." )
                    # go to next entry by increasing index by __sz_minimum_information_size
                    index += self.__sz_minimum_information_size
                else:
                    # TestFailed bit is set, so we can expect some error information
                    # increase by: __sz_status, __sz_trip_counter, __sz_aging_counter, __sz_occurrence_counter, __sz_snapshot_index to get to the size entry
                    print( "  Status " + str( hex( self.__dem_log_master_file[index] ) ) )
                    index += ( self.__sz_status )
                    print( "  Trip Counter " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_trip_counter )
                    print( "  Aging Counter " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_aging_counter )
                    print( "  Occurrence Counter " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_occurrence_counter )
                    print( "  Index Snapshot " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_snapshot_index )
                    SnapshotDataRecordsSize = self.__get64Value(self.__dem_log_master_file,index)
                    print( "  SnapshotDataRecordsSize " + str( SnapshotDataRecordsSize ) )
                    index += self.__sz_snapshot_data_records_size

                    for entry in range (0, SnapshotDataRecordsSize):
                        if (self.get_content_len() < (index + self.__sz_snapshot_record_number + self.__sz_snapshot_data_repo_size)):
                            print("ERROR: Parsing error in bytearray. Exceeding memory")
                            return 0
                        print( "  - SnapshotRecordNumber " + str( str( self.__dem_log_master_file[index] ) ) )
                        index += self.__sz_snapshot_record_number
                        SnapshotDataRepoSize = self.__get64Value(self.__dem_log_master_file,index)
                        print( "  - SnapshotDataRepoSize" + str( SnapshotDataRepoSize ) )
                        index += self.__sz_snapshot_data_repo_size

                        for snapshotDataRepoEntry in range (0, SnapshotDataRepoSize):
                            if (self.get_content_len() < (index + self.__sz_snapshot_did_content_size)):
                                print("ERROR: Parsing error in bytearray. Exceeding memory")
                                return 0

                            # increase index by 2 to get to data.size() field
                            index += self.__sz_snapshot_did
                            dataSize = self.__get64Value(self.__dem_log_master_file,index)
                            print( "  - dataSize " + str( dataSize ) )
                            index += self.__sz_snapshot_content_size

                            if (self.get_content_len() < (index + dataSize)):
                                print("ERROR: self.__dem_log_master_file too small. We got " + str(self.get_content_len()) + " but expect " + str(index + dataSize) + " -- index == " + str(index))
                                return 0
                            index += dataSize

                    print( "  Index ExtendedData " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_extended_index )
                    ExtendedDataRecordsSize = self.__get64Value(self.__dem_log_master_file,index)
                    print( "  ExtendedDataRecordsSize " + str( ExtendedDataRecordsSize ) )
                    index += self.__sz_extended_data_records_size

                    for entry in range (0, ExtendedDataRecordsSize):
                        if (self.get_content_len() < (index + self.__sz_extended_record_number + self.__sz_extended_data_repo_size)):
                            print("ERROR: Parsing error in bytearray. Exceeding memory")
                            return 0
                        # i.e. increase index by: __sz_extended_record_ number
                        print( "  - ExtendedRecordNumber " + str( str( self.__dem_log_master_file[index] ) ) )
                        index += self.__sz_extended_record_number
                        ExtendedDataRepoSize = self.__get64Value(self.__dem_log_master_file,index)
                        print( "  - ExtendedDataRepoSize" + str( ExtendedDataRepoSize ) )
                        index += self.__sz_extended_data_repo_size

                        for extendedDataRepoEntry in range (0, ExtendedDataRepoSize):
                            if (self.get_content_len() < (index + self.__sz_extended_content_size)):
                                print("ERROR: Parsing error in bytearray. Exceeding memory")
                                return 0

                            dataSize = self.__get64Value(self.__dem_log_master_file,index)
                            print( "  - dataSize " + str( dataSize ) )
                            index += self.__sz_extended_content_size

                            if (self.get_content_len() < (index + dataSize)):
                                print("ERROR: self.__dem_log_master_file too small. We got " + str(self.get_content_len()) + " but expect " + str(index + dataSize) + " -- index == " + str(index))
                                return 0
                            index += dataSize

                if((self.get_content_len() > index) and (self.get_content_len() < (self.__sz_minimum_information_size + index))):
                    print("ERROR: Error: remaining bytes do not fit into new entry")
                    return 0

        print( "ERROR: Parsing error in bytearray. Exceeding memory")
        return 0


    def contains_error_entry(self, snapshot_info:list, extended_info:list, expectedNumberOfDTCs=None):
        """
        This function returns False, False, False, if there is some parsing error in the self.__dem_log_master_file or of the expectedNumberOfDTCs does not fit to what has been found
        This function returns True as first result, if self.__dem_log_master_file contains at least one error entry (2f or 27). Otherwise False is returned.
        This function returns True as second result, if all elements in snapshot_info have been found exactly once in the self.__dem_log_master_file. Otherwise False is returned.
        This function returns True as third result, if all elements in snapshot_info have been found at least  once in the self.__dem_log_master_file. Otherwise False is returned.
        This function returns True as fourth result, if all elements in extended_info have been found exactly once in the self.__dem_log_master_file. Otherwise False is returned.
        This function returns True as fifth result, if all elements in extended_info have been found at least  once in the self.__dem_log_master_file. Otherwise False is returned.
        """
        dummy = ScopeTrace('contains_error_entry')
        (dummy)

        if self.__file_initialized:
            index = 0
            errorEntryFound = False
            # create array of size snapshot_info and init with 0
            snapshotEntryFoundList = [0] * len(snapshot_info)
            extendedEntryFoundList = [0] * len(extended_info)
            numberOfEntries = 0

            # minimum information is status (1 Byte), TripCounter (1 Byte), AgingCounter (1 Byte), OccurrenceCounter (1 Byte), m_SnapshotDataRecordNumberIndex (1 Byte), m_SnapshotDataRecords.size() (8 Bytes), m_ExtendedDataRecordNumberIndex (1 Byte) and m_ExtendedDataRecords.size() (8 Bytes)
            # i.e. at least __sz_minimum_information_size Bytes need to be there for a complete entry
            while ((index + self.__sz_minimum_information_size) <= self.get_content_len()):
                print( "Entry: " + str( numberOfEntries ) )
                numberOfEntries += 1
                if (self.contains_cleared_content_at_index(index)):
                    print( "Entry contains only cleared content." )
                    # go to next entry by increasing index by __sz_minimum_information_size
                    index += self.__sz_minimum_information_size
                elif ((self.__dem_log_master_file[index] & 0x1) == 0x1):
                    # TestFailed bit is set, so we can expect some error information
                    # increase by: __sz_status, __sz_trip_counter, __sz_aging_counter, __sz_occurrence_counter, __sz_snapshot_index to get to the size entry
                    print( "  Status " + str( hex( self.__dem_log_master_file[index] ) ) )
                    index += ( self.__sz_status )
                    print( "  Trip Counter " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_trip_counter )
                    print( "  Aging Counter " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_aging_counter )
                    print( "  Occurrence Counter " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_occurrence_counter )
                    print( "  Index Snapshot " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_snapshot_index )
                    SnapshotDataRecordsSize = self.__get64Value(self.__dem_log_master_file,index)
                    print( "  SnapshotDataRecordsSize " + str( SnapshotDataRecordsSize ) )
                    index += self.__sz_snapshot_data_records_size

                    for entry in range (0, SnapshotDataRecordsSize):
                        if (self.get_content_len() < (index + self.__sz_snapshot_record_number + self.__sz_snapshot_data_repo_size)):
                            print("ERROR: Parsing error in bytearray. Exceeding memory")
                            return False, False, False, False, False
                        # value of SnapshotRecordNumber can be ignored in this test
                        # i.e. increase index by: __sz_snapshot_record_ number
                        print( "  - SnapshotRecordNumber " + str( str( self.__dem_log_master_file[index] ) ) )
                        index += self.__sz_snapshot_record_number
                        SnapshotDataRepoSize = self.__get64Value(self.__dem_log_master_file,index)
                        print( "  - SnapshotDataRepoSize" + str( SnapshotDataRepoSize ) )
                        index += self.__sz_snapshot_data_repo_size

                        for snapshotDataRepoEntry in range (0, SnapshotDataRepoSize):
                            if (self.get_content_len() < (index + self.__sz_snapshot_did_content_size)):
                                print("ERROR: Parsing error in bytearray. Exceeding memory")
                                return False, False, False, False, False
                            l_DID = self.__dem_log_master_file[index]+(self.__dem_log_master_file[index+1]<<8)
                            print( "  - DID " + str( hex( l_DID ) ) + " (" + str( l_DID ) + ")" )

                            for snapshot_info_nr in range (0, len(snapshot_info)):
                                # print (__get16Value(self.__dem_log_master_file, index), int(snapshot_info[snapshot_info_nr][0]))
                                if (self.__get16Value(self.__dem_log_master_file, index) == snapshot_info[snapshot_info_nr][0]) and (self.__get64Value(self.__dem_log_master_file, index+2) == len(snapshot_info[snapshot_info_nr][1])):
                                    data_fits = True
                                    for data_index in range (0, len(snapshot_info[snapshot_info_nr][1])):
                                        if self.__dem_log_master_file[index+self.__sz_snapshot_did_content_size + data_index] != snapshot_info[snapshot_info_nr][1][data_index]:
                                            print("ERROR: difference at index", data_index, self.__dem_log_master_file[index+self.__sz_snapshot_did_content_size + data_index], snapshot_info[snapshot_info_nr][1][data_index])
                                            data_fits = False
                                            break
                                    if data_fits:
                                        snapshotEntryFoundList[snapshot_info_nr] = snapshotEntryFoundList[snapshot_info_nr] + 1
                            # increase index by 2 to get to data.size() field
                            index += self.__sz_snapshot_did
                            dataSize = self.__get64Value(self.__dem_log_master_file,index)
                            print( "  - dataSize " + str( dataSize ) )
                            index += self.__sz_snapshot_content_size

                            if (self.get_content_len() < (index + dataSize)):
                                print("ERROR: self.__dem_log_master_file too small. We got " + str(self.get_content_len()) + " but expect " + str(index + dataSize) + " -- index == " + str(index))
                                return False, False, False, False, False
                            index += dataSize
                    print( "  Index ExtendedData " + str( self.__dem_log_master_file[index] ) )
                    index += ( self.__sz_extended_index )
                    ExtendedDataRecordsSize = self.__get64Value(self.__dem_log_master_file,index)
                    print( "  ExtendedDataRecordsSize " + str( ExtendedDataRecordsSize ) )
                    index += self.__sz_extended_data_records_size

                    for entry in range (0, ExtendedDataRecordsSize):
                        if (self.get_content_len() < (index + self.__sz_extended_record_number + self.__sz_extended_data_repo_size)):
                            print("ERROR: Parsing error in bytearray. Exceeding memory")
                            return False, False, False, False, False
                        # value of ExtendedRecordNumber can be ignored in this test
                        # i.e. increase index by: __sz_extended_record_ number
                        print( "  - ExtendedRecordNumber " + str( str( self.__dem_log_master_file[index] ) ) )
                        index += self.__sz_extended_record_number
                        ExtendedDataRepoSize = self.__get64Value(self.__dem_log_master_file,index)
                        print( "  - ExtendedDataRepoSize" + str( ExtendedDataRepoSize ) )
                        index += self.__sz_extended_data_repo_size

                        for extendedDataRepoEntry in range (0, ExtendedDataRepoSize):
                            if (self.get_content_len() < (index + self.__sz_extended_content_size)):
                                print("ERROR: Parsing error in bytearray. Exceeding memory")
                                return False, False, False, False, False

                            for extended_info_nr in range (0, len(extended_info)):
                                if (self.__get64Value(self.__dem_log_master_file, index) == len(extended_info[extended_info_nr])):
                                    data_fits = True
                                    for data_index in range (0, len(extended_info[extended_info_nr])):
                                        if self.__dem_log_master_file[index+self.__sz_extended_content_size + data_index] != extended_info[extended_info_nr][data_index]:
                                            print("ERROR: difference at index", data_index, self.__dem_log_master_file[index+self.__sz_extended_content_size + data_index], extended_info[extended_info_nr][data_index])
                                            data_fits = False
                                            break
                                    if data_fits:
                                        extendedEntryFoundList[extended_info_nr] = extendedEntryFoundList[extended_info_nr] + 1
                            dataSize = self.__get64Value(self.__dem_log_master_file,index)
                            print( "  - dataSize " + str( dataSize ) )
                            index += self.__sz_extended_content_size

                            if (self.get_content_len() < (index + dataSize)):
                                print("ERROR: self.__dem_log_master_file too small. We got " + str(self.get_content_len()) + " but expect " + str(index + dataSize) + " -- index == " + str(index))
                                return False, False, False, False, False
                            index += dataSize
                    errorEntryFound = True
                else:
                    # If we get here, we have to check if the elif (or even the if) condition above should be changed
                    print("ERROR: Error: We should not come here")
                    return False, False, False, False, False

                if((self.get_content_len() > index) and (self.get_content_len() < (self.__sz_minimum_information_size + index))):
                    print("ERROR: Error: remaining bytes do not fit into new entry")
                    return False, False, False, False, False

            if (expectedNumberOfDTCs is not None) and (numberOfEntries != expectedNumberOfDTCs):
                print(f"ERROR: numberOfEntries {numberOfEntries} although {expectedNumberOfDTCs} had been expected")
                return False, False, False, False, False

            # check if all entries in snapshotEntryFoundList have been found exactly once.
            # Only in this case allSnapshotEntriesFoundExactlyOnce remains True
            # Also check if all entries in snapshotEntryFoundList have been found at least once.
            # Only in this case allSnapshotEntriesFoundAtLeastOnce remains True
            # check if all entries in extendedEntryFoundList have been found exactly once.
            # Only in this case allExtendedEntriesFoundExactlyOnce remains True
            # Also check if all entries in extendedEntryFoundList have been found at least once.
            # Only in this case allExtendedEntriesFoundAtLeastOnce remains True
            allSnapshotEntriesFoundExactlyOnce = True
            allSnapshotEntriesFoundAtLeastOnce = True
            allExtendedEntriesFoundExactlyOnce = True
            allExtendedEntriesFoundAtLeastOnce = True
            for snapshot_info_nr in range (0, len(snapshot_info)):
                print(f"number of entries found at index {snapshot_info_nr}: {snapshotEntryFoundList[snapshot_info_nr]}")
                if snapshotEntryFoundList[snapshot_info_nr] == 0:
                    allSnapshotEntriesFoundExactlyOnce = False
                    allSnapshotEntriesFoundAtLeastOnce = False
                    break
                elif snapshotEntryFoundList[snapshot_info_nr] > 1:
                    allSnapshotEntriesFoundExactlyOnce = False

            for extended_info_nr in range (0, len(extended_info)):
                print(f"number of entries found at index {extended_info_nr}: {extendedEntryFoundList[extended_info_nr]}")
                if extendedEntryFoundList[extended_info_nr] == 0:
                    allExtendedEntriesFoundExactlyOnce = False
                    allExtendedEntriesFoundAtLeastOnce = False
                    break
                elif extendedEntryFoundList[extended_info_nr] > 1:
                    allExtendedEntriesFoundExactlyOnce = False

            print( "errorEntryFound                    == " + str( errorEntryFound ) )
            print( "allSnapshotEntriesFoundExactlyOnce == " + str( allSnapshotEntriesFoundExactlyOnce ) )
            print( "allSnapshotEntriesFoundAtLeastOnce == " + str( allSnapshotEntriesFoundAtLeastOnce ) )
            print( "allExtendedEntriesFoundExactlyOnce == " + str( allExtendedEntriesFoundExactlyOnce ) )
            print( "allExtendedEntriesFoundAtLeastOnce == " + str( allExtendedEntriesFoundAtLeastOnce ) )
            return errorEntryFound, allSnapshotEntriesFoundExactlyOnce, allSnapshotEntriesFoundAtLeastOnce, allExtendedEntriesFoundExactlyOnce, allExtendedEntriesFoundAtLeastOnce
        return False, False, False, False, False
