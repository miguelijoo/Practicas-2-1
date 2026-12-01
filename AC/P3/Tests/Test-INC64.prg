# Contenido al ACC
0000    000A
#Contenido al QR
0001    00FB
# NUM
0002    AB30
0003    FFFF
0004    209A
0005    6767
@
0006
@
#Se carga en ACC y QR para probar que no se cambian
LDAQ     0000
INC64   0002
HALT
