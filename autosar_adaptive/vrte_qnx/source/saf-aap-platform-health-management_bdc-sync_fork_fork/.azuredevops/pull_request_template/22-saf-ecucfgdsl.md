# EcuCfgDsl in SAF team

SAF Team specific checklist for EcuCfgDsl file.

## Checklist

- [ ] The major version of the dsl file is updated for breaking changes with AUTOSAR configuration structure.
- [ ] The minor version of the dsl file is updated for compatible changes/bugfixes for AUTOSAR configuration structure.
- [ ] Version checks in the Factory component are updated if needed.
- [ ] For existence checks, "exists(it)" is used instead of "it.exists()".
- [ ] All tests pass without errors.
- [ ] Code coverage of the ecucfgdsl file (Structure and Transform) > 90%.
- [ ] Are the mocks files (phm_generated_flatcfg.h, MockFlatBuffer.hpp) updated based on the ecucfgdsl changes.
- [ ] Are new constraints in the dsl file communicated with the STUDIO team.
