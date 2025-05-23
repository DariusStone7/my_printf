#include <stdio.h>
#include <unistd.h>
#include <stdarg.h>

int my_putcharr(char c){
    return write(1, &c, 1);
}

int my_putstr(char *str){
    int i = 0;

    while(str[i] != '\0'){
        my_putcharr(str[i]);
        i++;
    }

    return i;
}

int my_put_int(int nbr){
    int sum = 0;
    int i = 0;
    char str[12];

    if(nbr == '0'){
        return  write(1, "0", 1);
    }
    if(nbr < 0){
        sum += write(1, "-", 1);
        nbr = -nbr;
    }
    while(nbr > 0){
        str[i++] = nbr % 10 + '0'; // Get the last number with nb % 10 and convert it to char with + '0'
        nbr /= 10; // Delete the last number
    }
    while(i >= 0){
        sum += write(1, &str[i], 1);
        i--;
    }

    return sum;
 }
 
int process_params(va_list* args, char after_percent){
    int sum = 0;
    char c = 0;
    char *str;
    int nbr;

    if(after_percent == 'c'){
        c = va_arg(*args, int);
        sum += my_putcharr(c);
    }
    else if(after_percent == 's'){
        str = va_arg(*args, char *);
        if(str != NULL) sum += my_putstr(str);
    }
    else if(after_percent == 'd'){
        nbr = va_arg(*args, int);
        sum += my_put_int(nbr);
    }
    // else if(after_percent == 'p'){
    //     sum += my_putstr(str);
    // }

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


int main(){
    int b = printf("Hello Wordl\n");
    int a = my_printf("Hello World\n");
    my_printf("a:%d, b:%d\n", a, b);
    my_printf("Hello World %c\n", 'a');
    my_printf("Hello World %s\n", "anna");
    my_printf("NULL %s!\n", (char *)NULL);
    my_printf("Hello World %d\n", 124);


    return 0;
}