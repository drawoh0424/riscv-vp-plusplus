#include "mini_printf.h"

#include <stdarg.h>

static volatile char *const TERMINAL_ADDR = (char *const)0x20000000u;

static int write_char(char ch) {
	*TERMINAL_ADDR = ch;
	return 1;
}

static int write_string(const char *text) {
	int written = 0;

	if (!text) {
		text = "(null)";
	}

	while (*text) {
		written += write_char(*text++);
	}

	return written;
}

static int write_unsigned(unsigned long value, unsigned int base, int uppercase) {
	static const char lower_digits[] = "0123456789abcdef";
	static const char upper_digits[] = "0123456789ABCDEF";
	const char *digits = uppercase ? upper_digits : lower_digits;
	char buffer[sizeof(unsigned long) * 8u];
	unsigned int pos = 0;
	int written = 0;

	if (value == 0) {
		return write_char('0');
	}

	while (value > 0) {
		buffer[pos++] = digits[value % base];
		value /= base;
	}

	while (pos > 0) {
		written += write_char(buffer[--pos]);
	}

	return written;
}

static int write_signed(long value) {
	if (value < 0) {
		unsigned long magnitude = (unsigned long)(-(value + 1)) + 1u;
		return write_char('-') + write_unsigned(magnitude, 10u, 0);
	}

	return write_unsigned((unsigned long)value, 10u, 0);
}

int printf(const char *format, ...) {
	va_list args;
	int written = 0;

	if (!format) {
		return 0;
	}

	va_start(args, format);

	while (*format) {
		int long_arg = 0;

		if (*format != '%') {
			written += write_char(*format++);
			continue;
		}

		format++;
		if (*format == 'l') {
			long_arg = 1;
			format++;
		}

		switch (*format) {
		case '\0':
			format--;
			break;
		case '%':
			written += write_char('%');
			break;
		case 'c':
			written += write_char((char)va_arg(args, int));
			break;
		case 's':
			written += write_string(va_arg(args, const char *));
			break;
		case 'd':
		case 'i':
			written += long_arg ? write_signed(va_arg(args, long)) : write_signed(va_arg(args, int));
			break;
		case 'u':
			written += long_arg ? write_unsigned(va_arg(args, unsigned long), 10u, 0)
			                    : write_unsigned(va_arg(args, unsigned int), 10u, 0);
			break;
		case 'x':
			written += long_arg ? write_unsigned(va_arg(args, unsigned long), 16u, 0)
			                    : write_unsigned(va_arg(args, unsigned int), 16u, 0);
			break;
		case 'X':
			written += long_arg ? write_unsigned(va_arg(args, unsigned long), 16u, 1)
			                    : write_unsigned(va_arg(args, unsigned int), 16u, 1);
			break;
		case 'p':
			written += write_string("0x");
			written += write_unsigned((unsigned long)va_arg(args, void *), 16u, 0);
			break;
		default:
			written += write_char('%');
			if (long_arg) {
				written += write_char('l');
			}
			written += write_char(*format);
			break;
		}

		format++;
	}

	va_end(args);
	return written;
}
