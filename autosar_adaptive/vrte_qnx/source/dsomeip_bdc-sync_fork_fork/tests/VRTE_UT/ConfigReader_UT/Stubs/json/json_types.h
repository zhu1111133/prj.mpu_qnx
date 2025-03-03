#ifndef JSON_TYPES_H_23849784978432
#define JSON_TYPES_H_23849784978432

namespace bosch
{
namespace vrte
{
namespace json
{

enum JsonError
{
    JSON_NO_ERROR = 0,  /**< No error. */
    JSON_OUT_OF_MEMORY, /**< Out of Memory while parsing. */
    JSON_PARSE_ERROR,   /**< The input fits not the JSON grammar. */
    JSON_CALL_ERROR,    /**< More recursive calles than parameterized are in the input. */
    JSON_STORER_ERROR,  /**< Storer reports an error, pasring was aborted. */
    JSON_MEMORY_ERROR   /**< Memory corruption. This means that something strange happened or an implementation bug. */
};

}
} // namespace vrte
} // namespace bosch

#endif
