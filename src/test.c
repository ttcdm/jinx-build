// #include <stdio.h>

// int main(void) {
//     // printf("\nHELLOWORLD HELLOWORLD HELLOWORLD\n\nHELLO FROM TEST\n\n");
//     printf("\n\n\nhihi from userspace!!\n\n");
//     return 0;
// }

#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *fp = fopen("text", "r+");
    printf("fd = %d\n", fileno(fp));

    if (!fp) {
        printf("fopen failed\n");
        return 1;
    }

    const char *msg = "Hello from OS file system test! 1234567890";
    size_t len = strlen(msg);

    if (fwrite(msg, 1, len, fp) != len ||
        fseek(fp, 0, SEEK_SET) != 0) {
        printf("write or seek failed\n");
        fclose(fp);
        return 1;
    }

    char buf[64] = {0};
    if (fread(buf, 1, len, fp) != len || memcmp(buf, msg, len) != 0) {
        printf("read failed: '%s'\n", buf);
        fclose(fp);
        return 1;
    }

    fclose(fp);
    printf("passed: %s\n", buf);
    return 0;
}
