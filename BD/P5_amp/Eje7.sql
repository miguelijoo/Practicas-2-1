clear screen;
set serveroutput on;

declare
    CURSOR cur_vot IS SELECT nombrecompleto FROM votantes ORDER BY nombrecompleto ASC;
    CURSOR cur_vot2 IS SELECT nombrecompleto FROM votantes ORDER BY nombrecompleto ASC;
    nombre votantes.nombrecompleto%TYPE;
    nombre2 votantes.nombrecompleto%TYPE;
    mayor NUMBER :=0;
    cont NUMBER :=0;
    inicial VARCHAR2(1 CHAR);
    inicialmayor VARCHAR2(1 CHAR);
    nombres VARCHAR2(200 CHAR) :=NULL;
begin
    OPEN cur_vot2;
    FETCH cur_vot2 INTO nombre2;
    FOR votante IN cur_vot LOOP
        FETCH cur_vot2 INTO nombre2;
        nombre := SUBSTR(votante.nombrecompleto, 1, INSTR(votante.nombrecompleto, ' ')-1);
        IF cont=0 THEN --Se asigna la inicial si el contador es 0
            inicial := SUBSTR(nombre, 1, 1);
        END IF;
        cont:=cont+1;
        IF cont=1 AND (cur_vot2%NOTFOUND OR SUBSTR(nombre2, 1, 1) <>inicial) THEN --Primer votante con una inicial y el siguiente es de distinta inicial
            nombres := nombre;
            dbms_output.put_line(inicial || ': ' || cont || ' votante (' || nombres || ')');
            IF cont>mayor THEN
                inicialmayor := inicial;
                mayor := cont;
            END IF;
            cont:=0;
            nombres:=NULL;
        ELSIF cont=1 AND NOT cur_vot2%NOTFOUND AND SUBSTR(nombre2, 1, 1) = inicial THEN --Primer votante con una inicial y el siguiente tiene la misma inicial
            nombres:=nombre || ', ';
        ELSIF cont>1 AND NOT cur_vot2%NOTFOUND AND SUBSTR(nombre2, 1, 1) = inicial THEN --El siguiente votante sigue siendo misma inicial y hay más de un votante con esa inicial
            nombres:= nombres || nombre || ', ';
        ELSIF cont>1 AND (cur_vot2%NOTFOUND OR SUBSTR(nombre2, 1, 1) <> inicial) THEN --El siguiente votante tiene diferente inicial y hay más de un votante con esa inicial
            nombres:= nombres || nombre;
            dbms_output.put_line(inicial || ': ' || cont || ' votantes (' || nombres || ')');
            IF cont>mayor THEN
                inicialmayor:=inicial;
                mayor:=cont;
            END IF;
            cont:=0;
            nombres:=NULL;
        END IF;
        
    END LOOP;
    dbms_output.put_line('La inicial más frecuente es la ' || inicialmayor || ' con ' || mayor || ' votantes.');
    CLOSE cur_vot2;
end;
/