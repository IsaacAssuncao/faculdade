--Quantidade de votos por opção

SELECT
    o.descricao,
    COUNT(v.id_voto_pk) AS total_votos
FROM tabela_opcao o
LEFT JOIN tabela_voto v
ON o.id_opcao_pk = v.id_opcao_fk
GROUP BY o.descricao
ORDER BY total_votos DESC;

--Quantidade de visualizações por enquete

SELECT
    e.id_enquete_pk,
    COUNT(v.id_visualizacao_pk) AS total_visualizacoes
FROM tabela_enquete e
LEFT JOIN visualizacao v
ON e.id_enquete_pk = v.id_enquete_fk
GROUP BY e.id_enquete_pk;

--Resultado final das enquetes

SELECT
    e.id_enquete_pk,
    r.descricao_resultado
FROM tabela_enquete e
INNER JOIN tabela_resultados r
ON e.id_enquete_pk = r.id_enquete_fk;