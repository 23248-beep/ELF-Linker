extern int math_global_var;
int add(int a, int b);

int main() {
    int result = add(10, math_global_var);
    return result;
}
