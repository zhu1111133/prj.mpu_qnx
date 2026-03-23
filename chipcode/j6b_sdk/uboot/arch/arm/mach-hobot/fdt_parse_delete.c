#include <common.h>
#include <linux/libfdt.h>
#include <dm/of.h>
#include <dm/of_access.h>
#include "mach/fdt_parse_delete.h"

int process_autoremove_map(void *fdt, char *alias_node, uint32_t hardware_conf)
{
	int aliases_node;
	const __be32 *prop;
	int len;
	int i, err, pos = 0, current_group = 0;
	int nodes_deleted = 0;

	printf("Processing %s hardware conf: 0x%x\n", alias_node, hardware_conf);

	aliases_node = fdt_path_offset(fdt, "/aliases");
	if (!aliases_node) {
		printf("Error: Could not find aliases node\n");
		return -FDT_ERR_NOTFOUND;
	}

	prop = fdt_getprop(fdt, aliases_node, alias_node, &len);
	if (!prop) {
		printf("no %s property, skip\n", alias_node);
		return 0;
	}

	debug("Selected hardware conf: %d\n", hardware_conf);

	int cell_count = len / sizeof(__be32);

	while (pos < cell_count) {
		uint32_t element_count = be32_to_cpu(prop[pos++]);

		if ((1U << current_group) & hardware_conf) {
			for (i = 0; i < element_count; i++, pos++) {
				int offset;

				offset = fdt_node_offset_by_phandle(fdt, fdt32_to_cpu(prop[pos]));
				if (offset < 0) {
					printf("Warning: Could not parse phandle at index %d\n", pos);
					continue;
				}

				printf("Deleting node with phandle 0x%x\n", 
					   be32_to_cpu(prop[pos]));

				err = fdt_del_node(fdt, offset);
				if (!err) {
					nodes_deleted++;
				} else {
					printf("Error deleting node: %s\n", fdt_strerror(err));
				}
			}
			break;
		} else {
			pos += element_count;
			current_group++;
		}
	}

	debug("Deleted %d nodes\n", nodes_deleted);
	return (nodes_deleted > 0) ? 0 : -1;
}