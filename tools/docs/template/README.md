# Template structure to be followed for SW Component Documentation

The file structure found in this folder can be directly transferred to the documentation folder of the corresponding component to adhere to the established documentation folder structure for any SW component related to MPC4 MCU components

**Replace sw_component string of each of the following rst files with respective SW component name**

1. <sw_component>_sw_req.rst

Depending on the component, Index.rst of respective component has to be appended to either fv_if/doc/index.rst or ppj_fvg4/doc/index.rst to establish document generation.

Format : .../.../<sw_component>/doc/index.rst
E.g.: fv_if/fv_evm/doc/index.rst will be appended to fv_if/doc/index.rst and ppj_fvg4/ov_net/doc/index.rst will be appended to ppj_fvg4/doc/index.rst

For more info on how to set up Docs-as-code for respective component, refer - https://inside-docupedia.bosch.com/confluence2/x/amsLIQ

# Support
Hemanth Sachithanandam (MS/EDB1-XC) <Sachithanandam.Hemanth@in.bosch.com>
