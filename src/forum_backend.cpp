#include "forum_backend.h"

// #include "logos_sdk.h"

int ForumBackend::add(int a, int b)
{
    int result = a + b;
    setStatus(QStringLiteral("%1 + %2 = %3").arg(a).arg(b).arg(result));
    return result;
}
