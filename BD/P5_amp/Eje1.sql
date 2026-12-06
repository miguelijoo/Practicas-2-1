clear screen;
set serveroutput on;

declare
    v_dni consultas.votante%TYPE;
    v_percentil NUMBER;
    min_consultas NUMBER;
    max_consultas NUMBER;
    n_consultas NUMBER;
    CURSOR cur_vot IS SELECT votante, COUNT(*) ncons FROM consultas WHERE MOD(votante, 2)=0 GROUP BY votante;
begin
    SELECT MIN(r.recuento), MAX(r.recuento)
    INTO min_consultas, max_consultas
    FROM (
            SELECT COUNT(*) AS recuento FROM consultas GROUP BY votante
         ) r;
    FOR participante IN cur_vot LOOP
        n_consultas := participante.ncons;
        v_percentil := (n_consultas-min_consultas) / (max_consultas -min_consultas) *100;
        dbms_output.put_line(participante.votante || ' está en el percentil ' || v_percentil);
    END LOOP;
    dbms_output.put_line('El rango considerado es [' || min_consultas || ',' || max_consultas || ']');
end;
/