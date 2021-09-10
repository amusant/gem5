#include <string.h>

size_t strlen(const char* s){
    size_t i=0;
    while(*(s++)!=0)i++;
    return i;
}
int strcmp(const char *s1 , const char *s2)
{ 
  while (*s1 != '\0' && *s1 == *s2)
    {
      s1++;
      s2++;
    }
  return (*(unsigned char *) s1) - (*(unsigned char *) s2);
}

size_t
strnlen (const char *str,
	size_t n)
{
  const char *start = str;

  while (n-- > 0 && *str)
    str++;

  return str - start;
}

char *
strrchr (const char *s,
	int i)
{
  const char *last = NULL;

  if (i)
    {
      while ((s=strchr(s, i)))
	{
	  last = s;
	  s++;
	}
    }
  else
    {
      last = strchr(s, i);
    }
		  
  return (char *) last;
}

char * strchr(const char *s1,int i)
{
  const unsigned char *s = (const unsigned char *)s1;
  unsigned char c = i;
  while (*s && *s != c)
    s++;
  if (*s == c)
    return (char *)s;
  return NULL;
}

char * strstr(const char *searchee ,const char *lookfor)
{
  if (*searchee == 0)
    {
      if (*lookfor)
	return (char *) NULL;
      return (char *) searchee;
    }
  while (*searchee)
    {
      size_t i;
      i = 0;
      while (1)
	{
	  if (lookfor[i] == 0)
	    {
	      return (char *) searchee;
	    }
	  if (lookfor[i] != searchee[i])
	    {
	      break;
	    }
	  i++;
	}
      searchee++;
    }
  return (char *) NULL;
}

char *
strchrnul (const char *s1,
	int i)
{
  char *s = strchr(s1, i);
  return s ? s : (char *)s1 + strlen(s1);
}
char*
strcpy (char *dst0,
	const char *src0)
{
  char *s = dst0;

  while ((*dst0++ = *src0++))
    ;

  return s;
}
char*
stpcpy (char *__restrict dst,
	const char *__restrict src)
{
  while ((*dst++ = *src++))
    ;
  return --dst;
}

void *
rawmemchr (const void *src_void,
	int c)
{
  const unsigned char *src = (const unsigned char *) src_void;
  unsigned char d = c;

  while (1)
    {
      if (*src == d)
        return (void *) src;
      src++;
    }
}

int 
strncmp (const char *s1,
	const char *s2,
	size_t n)
{

  if (n == 0)
    return 0;

  while (n-- != 0 && *s1 == *s2)
    {
      if (n == 0 || *s1 == '\0')
	break;
      s1++;
      s2++;
    }

  return (*(unsigned char *) s1) - (*(unsigned char *) s2);
}