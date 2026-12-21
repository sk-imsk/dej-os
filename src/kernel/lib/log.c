#include <dej/kernel.h>
#include <dej/lock.h>
#include <dej/numbers.h>
#include <stdarg.h>
#include "../hal/early.h"

/*
static lock_t logs_lock = {
	.held = false,
	.holding_cpu = negative_one
};
*/

static void _early_logs(const char *c){
	if (!c) return;

	while (*c) {
		e_logc(*c++);
	}
}
const char g_HexChars[] = "0123456789abcdef";
static void early_vlogf_unsigned(unsigned long long number, int radix)
{
    char buffer[thirty_two];
    int pos = zero;

    // convert number to ASCII
    do
    {
        unsigned long long rem = number % radix;
        number /= radix;
        buffer[pos++] = g_HexChars[rem];
    } while (number > zero);

    // print number in reverse order
    while (--pos >= zero)
        e_logc(buffer[pos]);
}

void early_vlogf_signed(long long number, int radix)
{
    if (number < zero)
    {
        e_logc('-');
        early_vlogf_unsigned(-number, radix);
    }
    else early_vlogf_unsigned(number, radix);
}

#define LOGF_STATE_NORMAL         zero
#define LOGF_STATE_LENGTH         one
#define LOGF_STATE_LENGTH_SHORT   two
#define LOGF_STATE_LENGTH_LONG    three
#define LOGF_STATE_SPEC           four

#define LOGF_LENGTH_DEFAULT       zero
#define LOGF_LENGTH_SHORT_SHORT   one
#define LOGF_LENGTH_SHORT         two
#define LOGF_LENGTH_LONG          three
#define LOGF_LENGTH_LONG_LONG     four




void early_vlog(const char * fmt, va_list args){

    int state = LOGF_STATE_NORMAL;
    int length = LOGF_LENGTH_DEFAULT;
    int radix = ten;
    bool sign = false;
    bool number = false;

    while (*fmt)
    {
        switch (state)
        {
            case LOGF_STATE_NORMAL:
                switch (*fmt)
                {
                    case '%':   state = LOGF_STATE_LENGTH;
                                break;
                    default:    e_logc(*fmt);
                                break;
                }
                break;

            case LOGF_STATE_LENGTH:
                switch (*fmt)
                {
                    case 'h':   length = LOGF_LENGTH_SHORT;
                                state = LOGF_STATE_LENGTH_SHORT;
                                break;
                    case 'l':   length = LOGF_LENGTH_LONG;
                                state = LOGF_STATE_LENGTH_LONG;
                                break;
                    default:    goto PRINTF_STATE_SPEC_;
                }
                break;

            case LOGF_STATE_LENGTH_SHORT:
                if (*fmt == 'h')
                {
                    length = LOGF_LENGTH_SHORT_SHORT;
                    state = LOGF_STATE_SPEC;
                }
                else goto PRINTF_STATE_SPEC_;
                break;

            case LOGF_STATE_LENGTH_LONG:
                if (*fmt == 'l')
                {
                    length = LOGF_LENGTH_LONG_LONG;
                    state = LOGF_STATE_SPEC;
                }
                else goto PRINTF_STATE_SPEC_;
                break;

            case LOGF_STATE_SPEC:
            PRINTF_STATE_SPEC_:
                switch (*fmt)
                {
                    case 'c':   e_logc((char)va_arg(args, int));
                                break;

                    case 's':
                                _early_logs(va_arg(args, const char*));
                                break;

                    case '%':   e_logc('%');
                                break;

                    case 'd':
                    case 'i':   radix = ten; sign = true; number = true;
                                break;

                    case 'u':   radix = ten; sign = false; number = true;
                                break;

                    case 'X':
                    case 'x':
                    case 'p': {
                                    uintptr_t ptr_val = (uintptr_t)va_arg(args, void *);
                                    _early_logs("0x");
                                    early_vlogf_unsigned((unsigned long long)ptr_val, sixteen);
                                    break;
                                }

                    case 'o':   radix = eight; sign = false; number = true;
                                break;


                    // ignore invalid spec
                    default:    break;
                }

                if (number)
                {
                    if (sign)
                    {
                        switch (length)
                        {
                        case LOGF_LENGTH_SHORT_SHORT:
                        case LOGF_LENGTH_SHORT:
                        case LOGF_LENGTH_DEFAULT:     early_vlogf_signed(va_arg(args, int), radix);
                                                        break;

                        case LOGF_LENGTH_LONG:        early_vlogf_signed(va_arg(args, long), radix);
                                                        break;

                        case LOGF_LENGTH_LONG_LONG:   early_vlogf_signed(va_arg(args, long long), radix);
                                                        break;
                        }
                    }
                    else
                    {
                        switch (length)
                        {
                        case LOGF_LENGTH_SHORT_SHORT:
                        case LOGF_LENGTH_SHORT:
                        case LOGF_LENGTH_DEFAULT:     early_vlogf_signed(va_arg(args, unsigned int), radix);
                                                        break;

                        case LOGF_LENGTH_LONG:        early_vlogf_signed(va_arg(args, unsigned  long), radix);
                                                        break;

                        case LOGF_LENGTH_LONG_LONG:   early_vlogf_signed(va_arg(args, unsigned  long long), radix);
                                                        break;
                        }
                    }
                }

                // reset state
                state = LOGF_STATE_NORMAL;
                length = LOGF_LENGTH_DEFAULT;
                radix = ten;
                sign = false;
                number = false;
                break;
        }

        fmt++;
    }

}


// will make real later
void fstrlog(const char *restrict mod, uint8_t level, const char *restrict msg, ...){
	e_logc('[');
	_early_logs(mod);
	_early_logs("] ");

	e_logc((char)level + '0');
	e_logc(' ');

	va_list args;

	va_start(args, msg);
	early_vlog(msg, args);
	va_end(args);

	e_logc('\n');
}
void early_strlog(const char *restrict mod, const char *restrict msg){

	e_logc('[');
	_early_logs(mod);
	_early_logs("] ");

	_early_logs(msg);
	e_logc('\n');

}
void early_fstrlog(const char *restrict mod, const char *restrict msg, ...){
	e_logc('[');
	_early_logs(mod);
	_early_logs("] ");

	va_list args;

	va_start(args, msg);
	early_vlog(msg, args);
	va_end(args);

	e_logc('\n');
}
