clear screen;
set serveroutput on;

declare
    CURSOR cur_vot IS SELECT nombrecompleto FROM votantes ORDER BY nombrecompleto ASC;
    CURSOR cur_vot2 IS SELECT nombrecompleto FROM votantes ORDER BY nombrecompleto ASC;
    nombre2 votantes.nombrecompleto%type;
    nombre votantes.nombrecompleto%type;
    cont NUMBER :=0;
    mayor NUMBER :=0;
    nombres VARCHAR2(100 CHAR);
    inicial VARCHAR2(1 CHAR);
    inicialmayor VARCHAR (1 CHAR);
begin
    OPEN cur_vot2;
    FETCH cur_vot2 INTO nombre2;
    FOR votante IN cur_vot LOOP
        cont := cont+1;
        FETCH cur_vot2 INTO nombre2;
        nombre := SUBSTR(votante.nombrecompleto, 1, INSTR(votante.nombrecompleto, ' ')-1);
        IF cont = 1 THEN
            inicial := SUBSTR(nombre, 1, 1);
            cont := cont+1;
            nombres := nombre || ', ';
        ELSE
            IF SUBSTR(nombre, 1, 1) = inicial AND SUBSTR(nombre2, 1, 1) = inicial THEN
                nombres := nombres || ', ' || nombre;
                cont := cont+1;
            ELSIF SUBSTR(nombre, 1, 1) = inicial AND (SUBSTR(nombre2, 1, 1) <> inicial OR cur_vot2%NOTFOUND) THEN
                cont := cont+1;
                nombres := nombres || ', ' || nombre;
                dbms_output.put_line(inicial || ': ' || cont || ' votantes(' || nombres || ')');
                IF cont>mayor THEN
                    mayor := cont;
                    inicialmayor := inicial;
                END IF;
                cont:=0;
                nombres := NULL;
            END IF;
        END IF;
    END LOOP;
    CLOSE cur_vot2;
    dbms_output.put_line('La inicial más frecuente es ' || inicialmayor || ' con ' || mayor || ' votantes.');
end;
/