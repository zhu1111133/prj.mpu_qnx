#######################################################
Local Crypto Provider with access to KeyStorageProvider
#######################################################

*********
Objective
*********

Read-only access to keystore for trusted apps that use LCP

********
Solution
********

* Use DN LCP implementation(same API code, same SVC code, linked via LCP specific ipc::Connection implementation)

* For better code separation, in DN daemon(this is already there in RB daemon):

  - make keym handlers abstract

    Add provider for keym classes and delegate actual implementation to these provider specific classes

  - make one RAM keystore per provider

    Common code in separate class which is used by provider specific class

* Add new svc handler(or reuse one) and new ipc request ID for sending key data to apps that use LCP

* What should the classes involved in keym do for LCP provider?

  - KeyStorageProvider

    - LoadKeySlot()

      Pretty much the same with one difference.
      Key data is not local, it must be retrieved from remote daemon(other process on same machine or remote machine).
      So:

      - perform IPC call to daemon; daemon returns key data(usage, algid, key material etc.)
      - insert key data received from daemon into RAM keystore

      This will lead to some minor adjustments in DN logic for the RAM keystore.
      Current implementation assumes key slots are present and loaded at startup.
      For LCP they will be loaded at runtime when user calls LoadKeySlot().

  - KeySlot

    - Open(): stays the same
    - Clear(), SaveCopy(): not allowed

  - IOInterface: stays the same

  - CryptoProvider

    - LoadObject: stays the same
    - Import

      Allowed for volatile container IOInterface

      Not allowed for key slot IOInterface

    - Export: stays the same

****************
Sequence diagram
****************

.. uml:: lcp_with_keys.plantuml
..   :scale: 100 %
