#include <assert.h>
#include <stdlib.h>
#include "auxpow_safety.h"

int main(void)
{
    const char *hash = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
    const char *invalid = "../3456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
    char path[512], expected[512], tiny[8];
    assert(auxpow_valid_hash(hash));
    assert(!auxpow_valid_hash(NULL));
    assert(!auxpow_valid_hash(invalid));
    assert(!auxpow_valid_hash(""));
    assert(!auxpow_valid_difficulty(NAN));
    assert(!auxpow_valid_difficulty(INFINITY));
    assert(!auxpow_valid_difficulty(0));
    assert(auxpow_valid_difficulty(1));
    assert(auxpow_candidate_path(path, sizeof(path), "/tmp/with spaces", hash, NULL, hash));
    snprintf(expected, sizeof(expected), "/tmp/with spaces/%s-%s.json", hash, hash);
    assert(!strcmp(path, expected));
    assert(auxpow_candidate_path(path, sizeof(path), "/tmp", hash, hash, hash));
    assert(!auxpow_candidate_path(tiny, sizeof(tiny), "/tmp", hash, NULL, hash));
    assert(!auxpow_candidate_path(path, sizeof(path), "/tmp", invalid, NULL, hash));
    assert(auxpow_run_helper("/bin/true", "literal; not shell") == 0);
    assert(auxpow_run_helper("/bin/false", "literal; not shell") == 1);
    assert(auxpow_run_helper("/nonexistent/auxpow-fixture", path) < 0);
    assert(auxpow_run_helper("true", path) < 0);
    return 0;
}
