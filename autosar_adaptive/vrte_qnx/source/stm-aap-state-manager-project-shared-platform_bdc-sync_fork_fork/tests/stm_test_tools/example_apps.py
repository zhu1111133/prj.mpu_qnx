__author__ = "VRTE STM team"
__copyright__ = "Robert Bosch GmbH, 2023"

from dataclasses import dataclass
import enum

@dataclass
class ExampleAppConfig:
    ''' Configuration of an example app '''

    binary_name: str
    process_identifier: str
    ecucfg_subfolder: str
    sync_trace: str = None
    log_app_id: str = None

class ExampleApp(enum.Enum):
    '''
    Configuration of the example app
    '''

    EXAMPLE_APP        = ExampleAppConfig('ara-exampleapp',                   'rb_stm_example_app',                 'ara_exampleapp',                   'EAPP: startup complete', 'EAPP')
    DIAG_MOCK          = ExampleAppConfig('ara-diagapp',                      'rb_stm_diag_mockapp',                'ara_diagapp',                      'DIAC: startup complete', 'DIAC')
    UCM_MOCK           = ExampleAppConfig('ara-urproxyapp',                   'rb_stm_updaterequest_mockapp',       'ara_urproxyapp',                   'UPRP: startup complete', 'UPRP')
    SMS_MOCK_CONTR     = ExampleAppConfig('ara-smsproxy-controller',          'rb_stm_sms_controller_proxy',        'ara-smsproxy-controller',          'SMSP: startup complete', 'SMSP')
    SMS_MOCK_A1        = ExampleAppConfig('ara-smsproxy-agent1',              'rb_stm_sms_agent1_proxy',            'ara-smsproxy-agent1',              'SMSP: startup complete', 'SMSP')
    SMS_MOCK_A2        = ExampleAppConfig('ara-smsproxy-agent2',              'rb_stm_sms_agent2_proxy',            'ara-smsproxy-agent2',              'SMSP: startup complete', 'SMSP')
    SMS_MOCK_ONESHOT   = ExampleAppConfig('ara-smsproxyapp-oneshot',          'rb_stm_state_machine_service_proxy', 'ara-smsproxyapp-oneshot',           None,                    'SMSP')
    SMS_MOCK_ONESHOT_A1= ExampleAppConfig('ara-smsproxyapp-oneshot-agent1',   'rb_stm_state_machine_service_proxy_a1','ara-smsproxyapp-oneshot-agent1',  None,                    'SMSP')
    SMS_MOCK_ONESHOT_A2= ExampleAppConfig('ara-smsproxyapp-oneshot-agent2',   'rb_stm_state_machine_service_proxy_a2','ara-smsproxyapp-oneshot-agent2',  None,                    'SMSP')
    DIAGMONITOR_MOCK   = ExampleAppConfig('ara-diagmonapp',                   'rb_dm',                              'ara-diagmonapp',                   'DIAM: startup complete', 'DIAM')
    ECURESET_MOCK      = ExampleAppConfig('ara-ecureqapp',                    'rb_stm_ecuresetclient_mockapp',      'ara_ecureqapp',                    'ECUR: startup complete', 'ECUR')
    PHMRECOVERY_MOCK   = ExampleAppConfig('ara-phmapp',                       'rb_stm_phmrecovery_mockapp',         'ara_phmapp',                        None,                    'PHMR')
    FGM_PROXY          = ExampleAppConfig('ara-fgproxyapp',                   'rb_stm_fgmproxy_mockapp',            'ara_fgproxyapp',                    'FGMP finished',         'FGMP')
    UPALLOWED_PROXY    = ExampleAppConfig('ara-updateallowed',                'rb_stm_updateallowed_mockapp',       'ara-updateallowed',                 'UPAL: startup complete','UPAL')
    TRIGOUTPROXY_CONTR = ExampleAppConfig('ara-triggeroutproxy-controller',   'rb_stm_triggerout_contr_mockapp',    'ara-triggeroutproxy-controller',    'TOSM: startup complete','TOSM')
    TRIGOUTPROXY_A1    = ExampleAppConfig('ara-triggeroutproxy-agent1',       'rb_stm_triggerout_agent1_mockapp',   'ara-triggeroutproxy-agent1',        'TOSM: startup complete','TOSM')
    TRIGOUTPROXY_A2    = ExampleAppConfig('ara-triggeroutproxy-agent2',       'rb_stm_triggerout_agent2_mockapp',   'ara-triggeroutproxy-agent2',        'TOSM: startup complete','TOSM')
    TRIGGEROUT_ONESHOT = ExampleAppConfig('ara-triggeroutsmproxyapp-oneshot', 'rb_stm_triggeroutsm_mockapp',        'ara-triggeroutsmproxyapp-oneshot',   None,                   'TOSM')
    TRIGGEROUT_ONESHOT_A1 = ExampleAppConfig('ara-triggeroutsmproxyapp-oneshot-agent1', 'rb_stm_triggeroutsm_mockapp_A1',        'ara-triggeroutsmproxyapp-oneshot-agent1', None, 'TOSM')
    TRIGGEROUT_ONESHOT_A2 = ExampleAppConfig('ara-triggeroutsmproxyapp-oneshot-agent2', 'rb_stm_triggeroutsm_mockapp_A2',        'ara-triggeroutsmproxyapp-oneshot-agent2', None, 'TOSM')
