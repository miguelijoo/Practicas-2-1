clear screen;
set serveroutput on;

declare
    CURSOR cur_resultado IS SELECT AVG(resultado) media, nombrecompleto, siglas, tipo, DECODE(tipo, 'Locales', 1, 'Autonomicas', 2, 'Generales', 3, 'Europeas', 4) rango
    FROM eventos_resultados, partidos, eventos WHERE idpartido=partido AND idevento=evento GROUP BY partido, tipo, siglas, nombrecompleto ORDER BY siglas ASC, nombrecompleto ASC, rango ASC;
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
        
        IF resumen.siglas IS NULL THEN
            dbms_output.put_line(resumen.nombrecompleto || ' obtuvo un resultado ' || resultado_texto || ' en las elecciones ' || resumen.tipo);
        ELSE
            dbms_output.put_line(resumen.siglas || ' obtuvo un resultado ' || resultado_texto || ' en las elecciones ' || resumen.tipo);
        END IF;
    END LOOP;
end;
/