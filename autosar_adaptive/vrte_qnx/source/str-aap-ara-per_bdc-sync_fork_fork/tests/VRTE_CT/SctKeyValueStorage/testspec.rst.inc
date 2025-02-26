.. test_spec:: SctKeyValueStorage
   :id: TS_COMPONENT_KEY_VALUE_STORAGE
   :status: accepted
   :tests: SC_PER_KEY_VALUE_STORAGE
   :satisfied_by: TR_COMPONENT_KEY_VALUE_STORAGE

   The ``key_value_storage`` component consists of a single unit - ``key_value_storage::KvsImpl`` and therefore does
   not need a separate component test. The unit test written for the class is sufficient to cover the testing
   requirements.