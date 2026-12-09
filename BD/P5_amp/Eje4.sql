clear screen;
set serveroutput on;
    CREATE TABLE votantesJovenes (
    dnijoven NUMBER(8,0) PRIMARY KEY,
    nombrecompletojoven VARCHAR2(64 BYTE),
    emailjoven VARCHAR2(32 BYTE),
    fechanacimientojoven DATE,
    sueldo NUMBER
    );
declare
    CURSOR cur_vot IS SELECT * FROM votantes;
begin
    FOR votante IN cur_vot LOOP
        IF votante.situacionlaboral = 'Activo' AND votante.fechanacimiento>='1/1/1981' THEN 
            INSERT INTO votantesJovenes VALUES (votante.dni, votante.nombrecompleto, votante.email, votante.fechanacimiento, 1500);
            dbms_output.put_line(votante.nombrecompleto || '( salario de 1500$) se ha añadido a la nueva tabla.');
        ELSIF votante.fechanacimiento>='1/1/1981' THEN
            INSERT INTO votantesJovenes VALUES (votante.dni, votante.nombrecompleto, votante.email, votante.fechanacimiento, 0);
            dbms_output.put_line(votante.nombrecompleto || '( salario de 0$) se ha añadido a la nueva tabla.');
        END IF;
    END LOOP;
end;
/
SELECT * FROM votantesJovenes;
DROP TABLE votantesJovenes;