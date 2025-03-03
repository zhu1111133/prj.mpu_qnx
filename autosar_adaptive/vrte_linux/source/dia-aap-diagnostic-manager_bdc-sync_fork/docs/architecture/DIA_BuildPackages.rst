..
    Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
    ============== -- H1
    -------------- -- H2
    ~~~~~~~~~~~~~~ -- H3
    ^^^^^^^^^^^^^^ -- H4

DIA Build Packages
==================

.. package:: dia-diagnostic-manager
    :id: BP_DIA_DIAGNOSTIC_MANAGER
    :status: accepted
    :includes:
        SB_dia_coreplugin_dem_base,
        SB_dia_coreplugin_dem_srvhdl,
        SB_dia_coreplugin_doip,
        SB_dia_coreplugin_ecureset,
        SB_dia_coreplugin_engine,
        SB_dia_coreplugin_props,
        SB_dia_coreplugin_roe,
        SB_dia_coreplugin_routines,
        SB_dia_coreplugin_security,
        SB_dia_coreplugin_srvhdl_internal,
        SB_dia_coreplugin_udd,
        SB_dia_ukernel,
        SB_dia_service_interfaces_vrte,
        SB_dia_vrte_dmconfig,
        SB_dia_vrte_flatcfg,
        SB_dia_vrteplugin_dcm,
        SB_dia_vrteplugin_dem,
        SB_dia_vrteplugin_rbdiag_eventmanagement,
        SB_dia_vrteplugin_rbdiag_udsservices,
        SB_rb_dm,
        SB_rb_diag

    ``dia-diagnostic-manager`` Conan Package.

    Here are the provided binaries:

    .. needflow::
        :filter: ('BP_DIA_DIAGNOSTIC_MANAGER' in id) or ('BP_DIA_DIAGNOSTIC_MANAGER' in includes_back)
        :link_types: includes
        :show_link_names:
        :config: lefttoright
        :scale: 70%
