typedef struct
{
    uint32_t	PwrDomId; /**< Power Domain Id */
    uint32_t      RegNum; /**< Register number */
    uint32_t	Offset; /**< Offset */
} PartitionManagement_PowerDomainRegGroupType;


/**
 * @struct PartitionManagement_StaticSetRegInfoType
 *
 * @NO{S65E01C01}
 * @brief The information of registers which should configure statically.
 */
typedef struct
{
    uint32_t	PwrDomId; /**< Power Domain Id */
    uint32_t      Addr; /**< Register address */
    uint32_t      Value; /**< Value to be written */
    int32_t      Mask; /** Bitmap representing register write permissions */
} PartitionManagement_StaticSetRegInfoType;
