clear screen;
set serveroutput on;

declare
    CURSOR cur_resultado IS SELECT AVG(resultado) media, nombrecompleto, siglas, tipo FROM eventos_resultados, partidos, eventos WHERE idpartido=partido AND idevento=evento GROUP BY partido, tipo, siglas, nombrecompleto ORDER BY nombrecompleto DESC, siglas DESC, tipo DESC;
    resultado_texto VARCHAR2(10);
begin
    FOR resumen IN cur_resultado LOOP
        IF 0<=resumen.media AND resumen.media<0.1 THEN
        resultado_texto := 'malo';
        ELSIF 0.1<=resumen.media AND resumen.media<0.3 THEN
        resultado_texto := 'medio';
        ELSE
        resultado_texto := 'bueno';
        END IF;
        
        IF resumen.siglas=NULL THEN
            dbms_output.put_line(resumen.nombrecompleto || ' obtuvo un resultado ' || resultado_texto || ' en las elecciones ' || resumen.tipo);
        ELSE
            dbms_output.put_line(resumen.nombrecompleto || ' obtuvo un resultado ' || resultado_texto || ' en las elecciones ' || resumen.tipo);
        END IF;
    END LOOP;
end;
/
SELECT * FROM eventos_resultados;
SELECT * FROM eventos;
SELECT * FROM partidos;