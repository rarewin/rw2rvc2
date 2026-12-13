int func_return_10()
{
	return 10;
}

int test_func_call_return_10()  /* */ /* 10 */
{
	return func_return_10();
}

int test_func_call_return_10_twice() /* */ /* 100 */
{
	return func_return_10() * func_return_10();
}

int test_func_call_return_10_three_times() /* */ /* 110 */
{
	return func_return_10() + func_return_10() * func_return_10();

}

int func_return_8()
{
	return 8;
}

int test_two_func_call() /* */ /* 180 */
{
	return func_return_8() * func_return_10() + func_return_10() * func_return_10();
}

int func_return_3_plus_func_call()
{
	return func_return_8() + 3;
}

int func_return_3()
{
	return 3;
}

int test_many_func_calls() /* */ /* 57 */
{
	return func_return_8() * func_return_3() + func_return_3() * func_return_3_plus_func_call();
}

int func_echo(int a)
{
	return a;
}

int test_func_arg() /* */ /* 17 */
{
	return func_echo(17);
}

int func_zero_args()
{
	return 100;
}

int test_func_zero_args() /* */ /* 100 */
{
	return func_zero_args();
}

int add_two(int x, int y)
{
	return x + y;
}

int test_func_two_args() /* */ /* 7 */
{
	return add_two(3, 4);
}

int add_three(int x, int y, int z)
{
	return x + y + z;
}

int test_func_three_args() /* */ /* 15 */
{
	return add_three(2, 5, 8);
}

int test_func_call_sp_align() /* */ /* 15 */
{
	return func_echo(1) + (func_echo(2) + (func_echo(3) + (func_echo(4) + func_echo(5))));
}

int func_no_return_val;

int func_without_return()
{
	func_no_return_val = 10;
}

int func_after_no_return()
{
	func_no_return_val = 99;
	return 99;
}

int test_func_without_return() /* */ /* 10 */
{
	func_no_return_val = 0;
	func_without_return();
	return func_no_return_val;
}

int func_partial_return_val;

int func_partial_return(int cond)
{
	if (cond) {
		func_partial_return_val = 1;
		return 1;
	}
	func_partial_return_val = 2;
}

int func_after_partial_return()
{
	func_partial_return_val = 99;
	return 99;
}

int test_func_partial_return() /* */ /* 2 */
{
	func_partial_return_val = 0;
	func_partial_return(0);
	return func_partial_return_val;
}

int fib(int n)
{
	if (n <= 1) {
		return n;
	}
	return fib(n - 1) + fib(n - 2);
}

int test_func_fib() /* */ /* 8 */
{
	return fib(6);
}

int factorial_after(int a)
{
	if (a <= 0) {
		return 1;
	}
	return factorial_after(a - 1) * a;
}

int test_func_factorial_after() /* */ /* 120 */
{
	return factorial_after(5);
}

int param_shadow_g;

int func_shadow_param(int param_shadow_g)
{
	param_shadow_g = param_shadow_g + 1;
	return param_shadow_g;
}

int test_func_param_shadow_global() /* */ /* 53 */
{
	param_shadow_g = 42;
	return func_shadow_param(10) + param_shadow_g;
}

int func_same_param_inner(int v, int w)
{
	return v * 2 + w;
}

int func_same_param_outer(int v, int w)
{
	return func_same_param_inner(v + 1, w + 2) + v + w;
}

int test_func_same_param_nested() /* */ /* 44 */
{
	return func_same_param_outer(10, 5);
}
