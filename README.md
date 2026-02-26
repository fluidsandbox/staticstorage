# Static Storage

Small template class that allows explicit control over the lifetime of (static) objects.

## Usage

This example demonstrates how to explicitly construct and destruct a hypothetical default allocator (`sbFoo`):

```cpp
class sbFoo
{
public:
	sbFoo()
		:
		foo(float(1))
	{
	}

	~sbFoo()
	{
		foo = float(0);
	}

	float foo;
};

static sbStaticStorage<sbFoo> s_defaultAllocator;

int main()
{
	printf("%p->foo = %f\n", s_defaultAllocator.Storage(), s_defaultAllocator.Storage()->foo);

	s_defaultAllocator.Create();

	printf("%p->foo = %f\n", s_defaultAllocator.Storage(), s_defaultAllocator.Storage()->foo);

	s_defaultAllocator.Destroy();

	printf("%p->foo = %f\n", s_defaultAllocator.Storage(), s_defaultAllocator.Storage()->foo);

	return 0;
}
```
