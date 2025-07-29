Configuration: Import Data
--------------------------

.. test_conf:: Keys ImportData Configuration
    :id: TC_KEYS_ImportData

    This document describes the import data for the keys QTs

.. _TC_KEYS_ImportData Session Object:

ImportData SessionObject
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
      "metadataVersionNumber": 0,
      "mObjectUidQwordMs": 71,
      "mObjectUidQwordLs": 7111,
      "mObjectUidVersionStamp": 71111,
      "mObjectSize": 16,
      "mObjectType": "kSymmetricKey",
      "mAlgId": "aes-128",
      "mContentAllowedUsage": 12,
      "mObjectEncoding": "raw",
      "mSessionFlag": true,
      "mObject": "5468617473206d79204b756e67204675"
   }

DER Encoded Blob

.. code-block:: raw

   0x303381010082014783021bc784030115c785011086010187010188010c8901008a01ff8b105468617473206d79204b756e67204675

.. _TC_KEYS_ImportData Symmetric Key:

ImportData Symmetric Key
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
      "metadataVersionNumber": 0,
      "mObjectUidQwordMs": 124,
      "mObjectUidQwordLs": 344,
      "mObjectUidVersionStamp": 564,
      "mObjectSize": 16,
      "mObjectType": "kSymmetricKey",
      "mAlgId": "aes-128",
      "mContentAllowedUsage": 4,
      "mObjectEncoding": "raw",
      "mSessionFlag": false,
      "mObject": "2b7e151628aed2a6abf7158809cf4f3c"
   }

DER Encoded Blob

.. code-block:: raw

   0x303281010082017c83020158840202348501108601018701018801048901008a01008b102b7e151628aed2a6abf7158809cf4f3c

.. _TC_KEYS_ImportData Public Key:

ImportData Public Key
~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
      "metadataVersionNumber": 0,
      "mObjectUidQwordMs": 12,
      "mObjectUidQwordLs": 34,
      "mObjectUidVersionStamp": 56,
      "mObjectSize": 32,
      "mObjectType": "kPublicKey",
      "mAlgId": "ed25519",
      "mContentAllowedUsage": 8,
      "mObjectEncoding": "raw",
      "mSessionFlag": false,
      "mObject": "3d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af46600"
   }
   
DER Encoded Blob

.. code-block:: raw
   
   0x304081010082010c8301228401388501208601038701078801088901008a01008b203d4017c3e843895a92b70aa74d1b7ebc9c982ccf2ec4968cc0cd55f12af46600

.. _TC_KEYS_ImportData Symmetric Key Extended Usage Flags:

ImportData Symmetric Key Extended Usage Flags
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

   {
      "metadataVersionNumber": 0,
      "mObjectUidQwordMs": 124,
      "mObjectUidQwordLs": 344,
      "mObjectUidVersionStamp": 564,
      "mObjectSize": 16,
      "mObjectType": "kSymmetricKey",
      "mAlgId": "aes-128",
      "mContentAllowedUsage": 48,
      "mObjectEncoding": "raw",
      "mSessionFlag": false,
      "mObject": "2b7e151628aed2a6abf7158809cf4f3c"
   }
   
DER Encoded Blob

.. code-block:: raw

   0x303281010082017c83020158840202348501108601018701018801308901008a01008b102b7e151628aed2a6abf7158809cf4f3c

.. _TC_KEYS_ImportData Symmetric Key Different AlgID:

ImportData Symmetric Key Different AlgID
~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: json

  {
  "metadataVersionNumber": 0,
  "mObjectUidQwordMs": 125,
  "mObjectUidQwordLs": 345,
  "mObjectUidVersionStamp": 564,
  "mObjectSize": 32,
  "mObjectType": "kSymmetricKey",
  "mAlgId": "AES-256",
  "mContentAllowedUsage": 4,
  "mObjectEncoding": "raw",
  "mSessionFlag": false,
  "mObject": "2b7e151628aed2a6abf7158809cf4f3c2b7e151628aed2a6abf7158809cf4f3c"
  }
   
DER Encoded Blob

.. code-block:: raw

   304281010082017d83020159840202348501208601018701038801048901008a01008b202b7e151628aed2a6abf7158809cf4f3c2b7e151628aed2a6abf7158809cf4f3c
