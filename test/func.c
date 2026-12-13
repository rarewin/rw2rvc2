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

int sum_eight(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8)
{
	return p1 + p2 * 2 + p3 * 4 + p4 * 8 + p5 * 16 + p6 * 32 + p7 * 64 + p8 * 128;
}

int test_func_eight_args() /* */ /* 1793 */
{
	return sum_eight(1, 2, 3, 4, 5, 6, 7, 8);
}

int test_func_eight_params(int q1, int q2, int q3, int q4, int q5, int q6, int q7, int q8) /* 1, 2, 3, 4, 5, 6, 7, 8 */ /* 1793 */
{
	return q1 + q2 * 2 + q3 * 4 + q4 * 8 + q5 * 16 + q6 * 32 + q7 * 64 + q8 * 128;
}
