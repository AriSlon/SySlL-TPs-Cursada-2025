int main() {
    int x = 42;
    int *x;
    long long y = -12345;
    float z = 3.14;
    char c = 'A';
    char* saludo = "Hola mundo";

    if (x > 10) {
        x = x + 1;
    }

    y = y * 2;
    z = z / 2.0;

    printf("%s\n", saludo);
}