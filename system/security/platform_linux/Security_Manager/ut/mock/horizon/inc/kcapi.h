#pragma once

#include <cstdint>
#include <iterator>

int kcapi_md_init(struct kcapi_handle **handle, const char *ciphername,
                  uint32_t flags);

ssize_t kcapi_md_update(struct kcapi_handle *handle, const uint8_t *buffer,
                        size_t len);

void kcapi_md_destroy(struct kcapi_handle *handle);

ssize_t kcapi_md_final(struct kcapi_handle *handle, uint8_t *buffer,
                       size_t len);
