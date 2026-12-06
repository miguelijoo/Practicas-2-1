clear screen;
set serveroutput on;
CREATE TABLE DNIERRORES(
        dni NUMBER(8, 0) NOT NULL,
        motivo_error VARCHAR2(100),
        CONSTRAINT pk_tabla PRIMARY KEY(dni)
    );
declare
    CURSOR cur_vot IS SELECT dni FROM votantes;
    cont NUMBER :=0;
    contdnis NUMBER :=0;
begin
    FOR votante IN cur_vot LOOP
        contdnis := contdnis+1;
        IF LENGTH(votante.dni)<8 THEN
            dbms_output.put_line(votante.dni);
            cont := cont+1;
            INSERT INTO DNIERRORES VALUES (votante.dni, 'El dni es menor de lo esperado.');
        ELSIF LENGTH(votante.dni)>8 THEN
            dbms_output.put_line(votante.dni);
            cont:=cont+1;
            INSERT INTO DNIERRORES VALUES (votante.dni, 'El dni es mayor de lo esperado.');
        END IF;
    END LOOP;
    dbms_output.put_line('Han fallado un total de ' || cont || ' DNIS del total de ' ||contdnis || 'dnis.');
end;
/
DROP TABLE DNIERRORES;
SELECT * FROM DNIERRORES;