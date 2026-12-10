clear screen;
set serveroutput on;

declare
    CURSOR cur_votjoven IS SELECT nombrecompletojoven FROM votantesjovenes;
    total NUMBER :=0;
    cont NUMBER :=0;
begin
    FOR votante IN cur_votjoven LOOP
        cont := LENGTH(SUBSTR(votante.nombrecompletojoven, 1, INSTR(votante.nombrecompletojoven, ' ')-1));
        total := total+cont;
        dbms_output.put_line(SUBSTR(votante.nombrecompletojoven, 1, INSTR(votante.nombrecompletojoven, ' ')) || ' tiene ' || cont || ' letras.');
        cont :=0;
    END LOOP;
    dbms_output.put_line('Hay un total de ' || total || ' letras.');
end;
/