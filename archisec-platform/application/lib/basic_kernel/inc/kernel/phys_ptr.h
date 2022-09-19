//physical pointer macro
//this propagate the way pointer are accessed (from TTBR0 or TTBR1)
#include <stddef.h> // for size_t
#include "common_def.h" //
#define typeof __typeof__ 

#define MACRO_JOIN(A,B) A##B
#define PHYS_ACCESS_MASK 0xffff000000000000ull
#define PHY_ACCESS(access,ptr_obj) ((ptr_obj.raw!=BAD_ADDR_ULL)?\
((typeof (ptr_obj.v))((PHYS_ACCESS_MASK&(size_t)access)|(~PHYS_ACCESS_MASK&((size_t)ptr_obj.raw))))\
:((typeof (ptr_obj.v))BAD_ADDR))
#define PHY_$(val) (PHY_PTR2(typeof (val))){NULL,(size_t)val}

//simplified arrow access return correct acces to  access->arrow_obj
#define PHY_(access,arrow_obj) PHY_ACCESS(access,access->arrow_obj)
#define PHY_typeof(ptr_obj) typeof(ptr_obj.v)

//define access$_arrow_obj as a local variable that contains the correct acces value for access->arrow_obj
#define PHY_LOCALS(access,arrow_obj) PHY_typeof(access->arrow_obj)  const access ## $_ ## arrow_obj =PHY_ACCESS(access,access->arrow_obj);

//define access$_dot_obj as a local variable that contains the correct acces value for access.dot_obj
#define PHY_LOCALS2(access,dot_obj)  PHY_typeof(access.dot_obj) const access ## $_ ## dot_obj =PHY_ACCESS(access,access.dot_obj);

//use this to restore the real type of a physical ptr



//use this macro to declare a physical ptr
#define PHY_PTR(type) union {type* v; size_t raw;}/*pointer to a physical address*/
#define PHY_PTR2(type) union {type v; size_t raw;}/*pointer to a physical address*/
#define PHY_ASSIGN(var,val) var.v = val;

//This the main difference between kernel lib and tools lib :
//-kernel libs expect access to propagate

//affectation can be direct by using "foo.v=a" for PHYS_PTR(bar_t) foo;
//but accesses have to be made using the PROPAGATE_ACCESS macro

//tp-3a101-13.enst.fr