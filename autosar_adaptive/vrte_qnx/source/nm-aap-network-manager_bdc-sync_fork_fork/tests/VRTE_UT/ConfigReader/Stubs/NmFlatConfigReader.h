#ifndef NM_FLAT_CONFIG_READER_H_INCLUDED
#define NM_FLAT_CONFIG_READER_H_INCLUDED

#include <LogManager.h>
#include <ara/core/abort.h>
#include <ara/core/vector.h>
#include <config_types.h>
#include <nm_flatcfg_generated.h>

namespace nm
{
class CNmFlatConfigReader
{
public:
    explicit CNmFlatConfigReader(CMachineDesignConfig&,
                                 ara::core::Vector<CNmInstantiationConfig>&,
                                 ara::core::Vector<CUdpNmClusterConfig>&,
                                 CSystemConfig& f_system,
                                 ara::core::Vector<CPncMappingConfig>&)
    {
        if (f_system.dummy == 0)
        {
            m_collect_return = false;
        }
        else
        {
            m_collect_return = true;
        }
    }
    ~CNmFlatConfigReader()
    {
    }

    bool collectNmConfig(const NMFlatBuffer::NMEcuCfg*)
    {
        return m_collect_return;
    }

private:
    bool m_collect_return{true};
};

} // namespace nm

#endif