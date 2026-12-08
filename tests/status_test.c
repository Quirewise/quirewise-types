#include "quirewise/types/status.h"

#include <stdio.h>
#include <string.h>

static int failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            fprintf(stderr, "FAIL: %s at line %d\n", #cond, __LINE__);      \
            failures++;                                                      \
        }                                                                    \
    } while (0)

int main(void)
{
    QwError error;

    CHECK(QW_STATUS_OK == 0);
    CHECK(qw_status_category(QW_STATUS_OK) == QW_CATEGORY_NONE);
    CHECK(qw_status_category(QW_STATUS_ERR_FORMAT) == QW_CATEGORY_FORMAT);
    CHECK(qw_status_category(QW_STATUS_ERR_RESOURCE_LIMIT) == QW_CATEGORY_RESOURCE);
    CHECK(strcmp(qw_status_name(QW_STATUS_ERR_FORMAT), "FORMAT") == 0);
    CHECK(strcmp(qw_category_name(QW_CATEGORY_RESOURCE), "resource") == 0);

    qw_error_clear(&error);
    CHECK(!qw_error_is_set(&error));
    qw_error_set(&error, QW_STATUS_ERR_FORMAT, "test/code", "broken input");
    CHECK(qw_error_is_set(&error));
    CHECK(error.status == QW_STATUS_ERR_FORMAT);
    CHECK(error.category == QW_CATEGORY_FORMAT);
    CHECK(strcmp(error.code, "test/code") == 0);
    CHECK(strcmp(error.message, "broken input") == 0);
    qw_error_set_location(&error, "page 3");
    CHECK(strcmp(error.location, "page 3") == 0);
    qw_error_set_remediation(&error, "resave the file");
    CHECK(strcmp(error.remediation, "resave the file") == 0);
    qw_error_set_flags(&error, 1, 1);
    CHECK(error.recoverable == 1 && error.partial == 1);
    qw_error_clear(&error);
    CHECK(error.status == QW_STATUS_OK && !qw_error_is_set(&error));

    if (failures != 0) {
        fprintf(stderr, "%d status check(s) failed\n", failures);
        return 1;
    }
    printf("status taxonomy checks passed\n");
    return 0;
}
