clear screen;
set serveroutput on;

declare
    CURSOR cur_vot IS SELECT nombrecompleto FROM votantes ORDER BY nombrecompleto ASC;
    nombre votantes.nombrecompleto%type;
    cont NUMBER :=0;
    contnombres NUMBER :=0;
    mayor NUMBER :=0;
    nombres VARCHAR2(100 CHAR);
begin
    FOR votante IN cur_vot LOOP
        contnombres := contnombres+1;
        nombre := SUBSTR(votante.nombrecompleto, 1, INSTR(votante.nombrecompleto, ' '));
        IF contnombres = 1 THEN
            
        END IF;
    END LOOP;
end;
/
SELECT nombrecompleto FROM votantes ORDER BY nombrecompleto ASC;