// void ft_to_hex(unsigned int n, char *buf, int *i){
//     // char * hex = "0123456789ABCDEF";
//     char * HEX = "0123456789abcdef";

//     if (n == 0){
//         buf = "0";
//         i = 1;
//         return;
//     }

//     while(n != 0){
//         int nibble = n & 15;

//         n = n >> 4;

//         buf[*i] = HEX[nibble];
//         *i = (*i)++;
//         buf[*i] = '\0';
//     }
// }