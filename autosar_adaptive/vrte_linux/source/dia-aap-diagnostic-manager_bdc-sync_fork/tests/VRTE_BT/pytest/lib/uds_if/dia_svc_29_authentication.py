# Copyright (c) 2023 ETAS GmbH. All rights reserved.

from lib.uds_if.dia_svc_baseclass import uds_svc_base


class SVC_29_Authentication(uds_svc_base):
    """
    Class for accessing Service 0x29 - Authentication
    """

    def __init__(self, f_doip_client):
        """
        constructor, needs a ref to doip_client as input
        """
        super().__init__(f_doip_client)

    def send_0x29_Authentication_Service(self, f_Data, logEnabled=1, f_ExpectedResponseString='69>', f_ecu_logical_address=None):
        return self.transmitMessage('29 %s' % f_Data, f_ExpectedResponseString=f_ExpectedResponseString, f_LogString='CC', f_LogEnabled=logEnabled, f_ecu_logical_address=f_ecu_logical_address).outcome.ok

    def VRTE_Authentication_Configuration(self, authSubFunction, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
        if isPositiveResponse:
            expectedResponseString = '69 {subFunc} {resp}'.format(
                subFunc=authSubFunction, resp=expectedResponseOrNRC)
        else:
            expectedResponseString = '7F 29 {nrc}'.format(
                nrc=expectedResponseOrNRC)
        return self.send_0x29_Authentication_Service('{subFunc}'.format(subFunc=authSubFunction), f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)

    def VRTE_Authentication_deAuthenticate(self, authSubFunction, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
        if isPositiveResponse:
            expectedResponseString = '69 {subFunc} {resp}'.format(
                subFunc=authSubFunction, resp=expectedResponseOrNRC)
        else:
            expectedResponseString = '7F 29 {nrc}'.format(
                nrc=expectedResponseOrNRC)
        return self.send_0x29_Authentication_Service('{subFunc}'.format(subFunc=authSubFunction), f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)

    def VRTE_Authentication_verifyCertificate(self, authSubFunction, commConfig, clientCertLength, certClient, clientChallengeLength, challengeClient, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
        if isPositiveResponse:
            expectedResponseString = '69 {subFunc} {resp}'.format(
                subFunc=authSubFunction, resp=expectedResponseOrNRC)
        else:
            expectedResponseString = '7F 29 {nrc}'.format(
                nrc=expectedResponseOrNRC)
        data = '{subFunc} {commCfg} {clCertLength} {clientCert} {clChlngLength} {clientChlng}'.format(
            subFunc=authSubFunction, commCfg=commConfig, clCertLength=clientCertLength, clientCert=certClient, clChlngLength=clientChallengeLength, clientChlng=challengeClient)
        return self.send_0x29_Authentication_Service(data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)

    def VRTE_Authentication_proofOfOwnership(self, authSubFunction, pownClientLength, pownClient, ephemeralPublicKeyClientLength, ephemeralPublicKeyClient, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
        if isPositiveResponse:
            expectedResponseString = '69 {subFunc} {resp}'.format(
                subFunc=authSubFunction, resp=expectedResponseOrNRC)
        else:
            expectedResponseString = '7F 29 {nrc}'.format(
                nrc=expectedResponseOrNRC)
        data = '{subFunc} {pownLen} {pown} {ephPubKeyLen} {ephPubKey}'.format(
            subFunc=authSubFunction, pownLen=pownClientLength, pown=pownClient, ephPubKeyLen=ephemeralPublicKeyClientLength, ephPubKey=ephemeralPublicKeyClient)
        return self.send_0x29_Authentication_Service(data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)

    def VRTE_Authentication_transmitCertificate(self, authSubFunction, certificateEvaluationId, lengthOfCertificateData, certificateData, expectedResponseOrNRC, isPositiveResponse, f_ecu_logical_address=None):
        if isPositiveResponse:
            expectedResponseString = '69 {subFunc} {resp}'.format(
                subFunc=authSubFunction, resp=expectedResponseOrNRC)
        else:
            expectedResponseString = '7F 29 {nrc}'.format(
                nrc=expectedResponseOrNRC)
        data = '{subFunc} {certEid} {certDataLen} {certData}'.format(
            subFunc=authSubFunction, certEid=certificateEvaluationId, certDataLen=lengthOfCertificateData, certData=certificateData)
        return self.send_0x29_Authentication_Service(data, f_ExpectedResponseString=expectedResponseString, f_ecu_logical_address=f_ecu_logical_address)
