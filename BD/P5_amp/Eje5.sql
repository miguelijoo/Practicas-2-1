clear screen;
set serveroutput on;
declare
    conttotal NUMBER :=0;
    contvalido NUMBER :=0;
    CURSOR cur_vot IS SELECT dni FROM votantes;
    contdni NUMBER :=0;
    sumadni NUMBER :=0;
begin
    FOR votante IN cur_vot LOOP
        conttotal := conttotal+1;
        WHILE contdni<LENGTH(votante.dni) LOOP
            sumadni:=sumadni+SUBSTR(votante.dni, contdni+1, 1);
            contdni:=contdni+1;
        END LOOP;
        IF MOD(sumadni, 3)=0 THEN
            dbms_output.put_line(votante.dni || ':suma de cifras ' || sumadni);
            contvalido := contvalido+1;
        END IF;
        sumadni :=0;
        contdni :=0;
    END LOOP;
    dbms_output.put_line('Hay ' || contvalido || ' de un total de ' || conttotal || ' cuya suma es múltiplo de 3.');
end;
/