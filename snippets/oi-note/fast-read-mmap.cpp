#include <ctype.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

typedef long long ll;

bool _f;
char* _c;
struct stat _s;
void read(ll* v) {
    *v = 0, _f = 0;
    while (!isdigit(*_c)) *_c++ == '-' && (_f = 1);
    while (isdigit(*_c)) *v = (*v << 1) + (*v << 3) + (*_c++ ^ 48);
    _f && (*v = ~*v + 1);
}

ll n, A, B;

main() {
    fstat(0, &_s);
    _c = (char*)mmap(0, _s.st_size, 1, 2, 0, 0);

    read(&A);
    read(&B);
    printf("%lld", A + B);
}
