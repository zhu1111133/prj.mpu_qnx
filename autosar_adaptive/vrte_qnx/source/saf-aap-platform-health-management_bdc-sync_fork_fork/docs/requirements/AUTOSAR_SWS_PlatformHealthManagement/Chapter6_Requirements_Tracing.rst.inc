********************
Requirements Tracing
********************

The following tables reference the requirements specified in [`DOC_RS_2d_RSPlatformHealthManagement`_] and links to the
fulfillment of these. Please note that if column \`\`Satisfied by'' is empty for a specific requirement this means that
this requirement is not fulfilled by this document.


   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | **Requirement**   | **Description**                                                                                                       | **Satisfied by**                                                      |
   +===================+=======================================================================================================================+=======================================================================+
   | [_`RS_HM_09159`]  | Health Monitoring shall be able to report supervision errors.                                                         | SWS_PHM_00101 SWS_PHM_00102 SWS_PHM_00103 SWS_PHM_00104 SWS_PHM_01147 |
   |                   |                                                                                                                       | SWS_PHM_01148                                                         |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_HM_09226`]  | Health Monitoring shall be able to wrongly trigger the serviced watchdogs.                                            | SWS_PHM_00104 SWS_PHM_00105 SWS_PHM_00106                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_HM_09237`]  | Health Monitoring shall provide an interface to Supervised Entities informing them about their Supervision State.     | SWS_PHM_00100 SWS_PHM_01134 SWS_PHM_01135 SWS_PHM_01136 SWS_PHM_01137 |
   |                   |                                                                                                                       | SWS_PHM_01146 SWS_PHM_01160 SWS_PHM_01161                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_HM_09249`]  | Health Monitoring shall support building safety-related systems.                                                      | SWS_PHM_00010 SWS_PHM_00100 SWS_PHM_00101 SWS_PHM_00102 SWS_PHM_00103 |
   |                   |                                                                                                                       | SWS_PHM_00104 SWS_PHM_00105 SWS_PHM_00106                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_HM_09254`]  | Health Monitoring shall provide an interface to Supervised Entities to report the currently reached Checkpoint.       | SWS_PHM_00321 SWS_PHM_00424 SWS_PHM_00425 SWS_PHM_00426 SWS_PHM_00458 |
   |                   |                                                                                                                       | SWS_PHM_01010 SWS_PHM_01123 SWS_PHM_01124 SWS_PHM_01125 SWS_PHM_01126 |
   |                   |                                                                                                                       | SWS_PHM_01127 SWS_PHM_01131 SWS_PHM_01132 SWS_PHM_01211 SWS_PHM_01212 |
   |                   |                                                                                                                       | SWS_PHM_01213 SWS_PHM_01214 SWS_PHM_01215 SWS_PHM_01227 SWS_PHM_01228 |
   |                   |                                                                                                                       | SWS_PHM_01229                                                         |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_IAM_00002`] | Position of Policy Enforcement                                                                                        | SWS_PHM_01229 SWS_PHM_01330                                           |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_IAM_00010`] | Adaptive applications shall only be able to use AUTOSAR Resources when authorized                                     | SWS_PHM_01229 SWS_PHM_01330                                           |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00001`] | The `Platform Health Management`_ shall provide a standardized header file structure for each service.                | SWS_PHM_00457 SWS_PHM_01002 SWS_PHM_01013 SWS_PHM_01020 SWS_PHM_01101 |
   |                   |                                                                                                                       | SWS_PHM_01114 SWS_PHM_01115 SWS_PHM_01122 SWS_PHM_01123 SWS_PHM_01127 |
   |                   |                                                                                                                       | SWS_PHM_01128 SWS_PHM_01132 SWS_PHM_01134 SWS_PHM_01135 SWS_PHM_01146 |
   |                   |                                                                                                                       | SWS_PHM_01211 SWS_PHM_01212 SWS_PHM_01213 SWS_PHM_01214 SWS_PHM_01215 |
   |                   |                                                                                                                       | SWS_PHM_01221 SWS_PHM_01222 SWS_PHM_01223 SWS_PHM_01224               |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   |                   |                                                                                                                       | SWS_PHM_01225                                                         |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00002`] | The service header files shall define the namespace for the respective service.                                       | SWS_PHM_00457 SWS_PHM_01005 SWS_PHM_01018 SWS_PHM_01113 SWS_PHM_01122 |
   |                   |                                                                                                                       | SWS_PHM_01123 SWS_PHM_01127 SWS_PHM_01128 SWS_PHM_01132 SWS_PHM_01134 |
   |                   |                                                                                                                       | SWS_PHM_01135 SWS_PHM_01146 SWS_PHM_01211 SWS_PHM_01212 SWS_PHM_01213 |
   |                   |                                                                                                                       | SWS_PHM_01214 SWS_PHM_01215 SWS_PHM_01221 SWS_PHM_01222 SWS_PHM_01223 |
   |                   |                                                                                                                       | SWS_PHM_01224 SWS_PHM_01225                                           |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00003`] | The `Platform Health Management`_ shall define how language specific data types are derived from modeled data types.  | SWS_PHM_00424 SWS_PHM_00425 SWS_PHM_00426 SWS_PHM_01116 SWS_PHM_01118 |
   |                   |                                                                                                                       | SWS_PHM_01119 SWS_PHM_01120 SWS_PHM_01121 SWS_PHM_01122 SWS_PHM_01129 |
   |                   |                                                                                                                       | SWS_PHM_01132 SWS_PHM_01133 SWS_PHM_01138 SWS_PHM_01139 SWS_PHM_01140 |
   |                   |                                                                                                                       | SWS_PHM_01141 SWS_PHM_01142 SWS_PHM_01143 SWS_PHM_01144 SWS_PHM_01145 |
   |                   |                                                                                                                       | SWS_PHM_01149 SWS_PHM_01150 SWS_PHM_01151 SWS_PHM_01152               |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   |                   |                                                                                                                       | SWS_PHM_01231 SWS_PHM_01232 SWS_PHM_01233 SWS_PHM_01234 SWS_PHM_01235 |
   |                   |                                                                                                                       | SWS_PHM_01236 SWS_PHM_01237 SWS_PHM_01238 SWS_PHM_01239               |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00101`] | `Platform Health Management`_ shall provide a standardized C++ interface for the reporting of `Checkpoint`_.          | SWS_PHM_00321 SWS_PHM_00424 SWS_PHM_00425 SWS_PHM_00426 SWS_PHM_00458 |
   |                   |                                                                                                                       | SWS_PHM_01010 SWS_PHM_01123 SWS_PHM_01124 SWS_PHM_01125 SWS_PHM_01127 |
   |                   |                                                                                                                       | SWS_PHM_01131 SWS_PHM_01132 SWS_PHM_01134 SWS_PHM_01135 SWS_PHM_01146 |
   |                   |                                                                                                                       | SWS_PHM_01211 SWS_PHM_01212 SWS_PHM_01213 SWS_PHM_01214 SWS_PHM_01215 |
   |                   |                                                                                                                       | SWS_PHM_01227 SWS_PHM_01228 SWS_PHM_01229                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00102`] | `Platform Health Management`_ shall provide a standardized C++ interface for the reporting of `Health Channel`_.      | SWS_PHM_00321 SWS_PHM_00457 SWS_PHM_00458 SWS_PHM_01010 SWS_PHM_01118 |
   |                   |                                                                                                                       | SWS_PHM_01119 SWS_PHM_01122 SWS_PHM_01124 SWS_PHM_01126 SWS_PHM_01128 |
   |                   |                                                                                                                       | SWS_PHM_01129 SWS_PHM_01131 SWS_PHM_01221 SWS_PHM_01222 SWS_PHM_01223 |
   |                   |                                                                                                                       | SWS_PHM_01224 SWS_PHM_01225 SWS_PHM_01328 SWS_PHM_01329 SWS_PHM_01330 |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00104`] | `Platform Health Management`_ shall derive the Supervision Mode from Function Group State(s).                         | SWS_PHM_00211 SWS_PHM_00212 SWS_PHM_00213 SWS_PHM_00214 SWS_PHM_00240 |
   |                   |                                                                                                                       | SWS_PHM_00241 SWS_PHM_00242 SWS_PHM_00243                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00108`] | `Platform Health Management`_ shall provide a standardized interface between `Platform Health Management`_ components | SWS_PHM_NA                                                            |
   |                   | used in a daisy chain.                                                                                                |                                                                       |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00109`] | `Platform Health Management`_ shall provide the `Daisy chaining`_ interface over `ara::com`_.                         | SWS_PHM_NA                                                            |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00111`] | `Platform Health Management`_ shall determine Supervision status                                                      | SWS_PHM_00201 SWS_PHM_00202 SWS_PHM_00203 SWS_PHM_00204 SWS_PHM_00205 |
   |                   |                                                                                                                       | SWS_PHM_00206 SWS_PHM_00207 SWS_PHM_00208 SWS_PHM_00209 SWS_PHM_00210 |
   |                   |                                                                                                                       | SWS_PHM_00211 SWS_PHM_00212 SWS_PHM_00213 SWS_PHM_00214 SWS_PHM_00215 |
   |                   |                                                                                                                       | SWS_PHM_00216 SWS_PHM_00217 SWS_PHM_00218 SWS_PHM_00219 SWS_PHM_00220 |
   |                   |                                                                                                                       | SWS_PHM_00221 SWS_PHM_00222 SWS_PHM_00223 SWS_PHM_00224               |
   |                   |                                                                                                                       | SWS_PHM_00225 SWS_PHM_00226 SWS_PHM_00227 SWS_PHM_00228 SWS_PHM_00229 |
   |                   |                                                                                                                       | SWS_PHM_00230 SWS_PHM_00231 SWS_PHM_00232 SWS_PHM_00233 SWS_PHM_00234 |
   |                   |                                                                                                                       | SWS_PHM_00235 SWS_PHM_00236 SWS_PHM_00237 SWS_PHM_00238 SWS_PHM_00239 |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_00112`] | `Platform Health Management`_ shall provide configurable delays of error reactions.                                   | SWS_PHM_00224 SWS_PHM_00225 SWS_PHM_00228 SWS_PHM_00229 SWS_PHM_00230 |
   |                   |                                                                                                                       | SWS_PHM_00231 SWS_PHM_00238 SWS_PHM_00239                             |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_09240`] | `Platform Health Management`_ shall support multiple occurrences of the same Supervised Entity.                       | SWS_PHM_01116 SWS_PHM_01120 SWS_PHM_01121 SWS_PHM_01123 SWS_PHM_01133 |
   |                   |                                                                                                                       | SWS_PHM_01211 SWS_PHM_01212 SWS_PHM_01213 SWS_PHM_01214 SWS_PHM_01215 |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_09241`] | Health Monitoring shall support multiple instances of Checkpoints in a Supervised Entity occurrence.                  | SWS_PHM_00424 SWS_PHM_00425 SWS_PHM_00426 SWS_PHM_01116 SWS_PHM_01120 |
   |                   |                                                                                                                       | SWS_PHM_01121 SWS_PHM_01133                                           |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_09255`] | `Platform Health Management`_ shall provide an interface to receive Health Channel supervision status                 | SWS_PHM_00010 SWS_PHM_00102                                           |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+
   | [_`RS_PHM_09257`] | `Platform Health Management`_ shall provide an interface to Supervised Entities to report their health status.        | SWS_PHM_00321 SWS_PHM_00457 SWS_PHM_00458 SWS_PHM_01010 SWS_PHM_01118 |
   |                   |                                                                                                                       | SWS_PHM_01119 SWS_PHM_01122 SWS_PHM_01124 SWS_PHM_01128 SWS_PHM_01129 |
   |                   |                                                                                                                       | SWS_PHM_01131 SWS_PHM_01221 SWS_PHM_01222 SWS_PHM_01223 SWS_PHM_01224 |
   |                   |                                                                                                                       | SWS_PHM_01225 SWS_PHM_01328 SWS_PHM_01329 SWS_PHM_01330               |
   +-------------------+-----------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------+

