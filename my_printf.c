#include <stdio.h>
#include <unistd.h>
#include <stdarg.h>

int num_len(int nbr){
    int len = 0;

    if(nbr <= 0) len ++;
    while(nbr){
        len++;
        nbr = nbr / 10;
    }
    return len;
}

int my_putcharr(char c){
    return write(1, &c, 1);
}

int my_putstr(char *str){
    int i = 0;
    if(!str) str = "(null)";
    while(str[i] != '\0'){
        my_putcharr(str[i]);
        i++;
    }
    return i;
}

int my_put_int(int nbr, int len, int base){
    int sum = 0;
    int i = 0;
    char str[20];
    char hex_digits[] = "0123456789ABCDEF";

    if(nbr == 0){
        return my_putcharr('0');
    }
    if(nbr < 0){
        if(len-1 <= 0) return 0;
        sum += my_putcharr('-');
        nbr = -nbr;
        len--;
    }
    while(nbr > 0){
        if(base == 16) str[i] = hex_digits[nbr % base];
        else str[i] = nbr % base + '0'; // Get the last number with nb % base and convert it to char with + '0'
        nbr /= base; // Delete the last number
        i++;
    }
    while(i > 0){
        i--;
        sum += my_putcharr(str[i]);
    }
    return sum;
 }

 int my_put_unsigned_int(int nbr, int base){
    int sum = 0;
    int i = 0;
    char str[20];
    unsigned int nb = (unsigned int)nbr;

    if(nb == 0){
        return  my_putcharr('0');
    }
    while(nb > 0){
        str[i] = nb % base + '0'; // Get the last number with nbr % base and convert it to char with + '0'
        nb /= base; // Delete the last number
        i++;
    }
    while(i > 0){
        i--;
        sum += my_putcharr(str[i]);
    }
    return sum;
 }
 
int print_address(void *p){
    unsigned long address = (unsigned long)p; //convert the memory address to unsigned int
    char result[20];
    int index = 0;
    char hex_digits[] = "0123456789abcdef";
    int found_non_zero = 0;

    if(p == NULL){
        return my_putstr("(nil)");
    }
    result[index++] = '0';
    result[index++] = 'x';

    // loop to scans the address 4 bits by 4 bits and convert it to hexadecimal
    for(int i=60; i>=0; i-=4){
        char c = hex_digits[(address >> i) & 0xF];
        if(!found_non_zero && c == '0'){
            continue;
        }
        found_non_zero = 1;
        result[index++] = c;
    }
    if(index == 2){
        result[index] = '0';
        index++;
    }
    return my_putstr(result);
}

int process_params(va_list* args, char after_percent){
    int sum = 0;
    int nbr;
    switch (after_percent) {
        case 'c':
            sum += my_putcharr(va_arg(*args, int));
            break;
        case 's':
            sum += my_putstr(va_arg(*args, char*));
            break;
        case 'd':
            nbr = va_arg(*args, int);
            sum += my_put_int(nbr, num_len(nbr), 10);
            break;
        case 'o':
            nbr = va_arg(*args, int);
            sum += my_put_int(nbr, num_len(nbr), 8);
            break;
        case 'x':
            nbr = va_arg(*args, int);
            sum += my_put_int(nbr, num_len(nbr), 16);
            break;
        case 'u':
            nbr = va_arg(*args, int);
            sum += my_put_unsigned_int(nbr, 10);
            break;
        case 'p':
            sum += print_address(va_arg(*args, void*));
            break;
    }
    return sum;
}

int my_printf(char * format, ...){
    va_list args;
    int sum = 0, i = 0;
    char percent = 0;

    va_start(args, format);

    while(format[i] != 0){
        if(format[i] == '%' && format[i+1] != '%'){
            percent = 1;
        }
        else if(percent == 1){
            sum += process_params(&args, format[i]);
            percent = 0;
        }
        else{
            sum += my_putcharr(format[i]);
        }

        i++;
    }
    va_end(args);

    return sum;
}


/* int main(){
    int b = printf("%d!\n", -27);
    int a = my_printf("%d!\n", -27);
    my_printf("a:%d, b:%d\n", a, b);
    my_printf("Hello World %c\n", 'a');
    my_printf("Hello World %s\n", "anna");
    my_printf("NULL STRING %s!\n", (char *)NULL);
    my_printf("%d!\n", -1337);
    my_printf("%o!\n", 1337);
    my_printf("%u!\n", -27);
    my_printf("%x!\n", 15);
    printf("%x!\n", 15);
    printf("%p\n", (void*)&a);
    my_printf("%p\n", (void*)&a);

    return 0;
} */