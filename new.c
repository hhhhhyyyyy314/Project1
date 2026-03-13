if (fgets(buf, sizeof(buf), stdin) == NULL) return;
buf[strcspn(buf, "\r\n")] = '\0';
strncpy(card.aName, buf, sizeof(card.aName) - 1);
card.aName[sizeof(card.aName) - 1] = '\0';

if (fgets(buf, sizeof(buf), stdin) == NULL) return;
buf[strcspn(buf, "\r\n")] = '\0';
strncpy(card.aPwd, buf, sizeof(card.aPwd) - 1);
card.aPwd[sizeof(card.aPwd) - 1] = '\0';

float balance = 0.0f;
for (;;) {
    printf("请输入开卡金额：");
    if (fgets(buf, sizeof(buf), stdin) == NULL) return;
    errno = 0;
    char* endptr = NULL;
    balance = strtof(buf, &endptr);
    if (endptr == buf) {
        printf("输入无效：请输入数字，例如 100 或 99.9\n");
        continue;
    }
    while (isspace((unsigned char)*endptr)) endptr++;
    if (*endptr != '\0' && *endptr != '\n') {
        printf("输入格式错误：发现多余字符。\n");
        continue;
    }
    if (errno == ERANGE) {
        printf("输入的数字超出范围。\n");
        continue;
    }
    break;
}