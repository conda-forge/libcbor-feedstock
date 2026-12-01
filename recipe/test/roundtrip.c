#include <cbor.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
  cbor_item_t *map = cbor_new_definite_map(1);
  if (!cbor_map_add(map, (struct cbor_pair){
                             .key = cbor_move(cbor_build_string("answer")),
                             .value = cbor_move(cbor_build_uint8(42))})) {
    return 1;
  }

  unsigned char *buffer;
  size_t buffer_size;
  size_t length = cbor_serialize_alloc(map, &buffer, &buffer_size);
  cbor_decref(&map);

  /* {"answer": 42} */
  const unsigned char expected[] = {0xa1, 0x66, 'a', 'n', 's', 'w', 'e', 'r', 0x18, 0x2a};
  if (length != sizeof(expected) || memcmp(buffer, expected, length) != 0) {
    fprintf(stderr, "unexpected encoding\n");
    return 1;
  }

  struct cbor_load_result result;
  cbor_item_t *loaded = cbor_load(buffer, length, &result);
  free(buffer);
  if (result.error.code != CBOR_ERR_NONE || !cbor_isa_map(loaded) ||
      cbor_map_size(loaded) != 1 ||
      cbor_get_uint8(cbor_map_handle(loaded)[0].value) != 42) {
    fprintf(stderr, "decode failed\n");
    return 1;
  }
  cbor_decref(&loaded);
  printf("libcbor %s round trip OK\n", CBOR_VERSION);
  return 0;
}
