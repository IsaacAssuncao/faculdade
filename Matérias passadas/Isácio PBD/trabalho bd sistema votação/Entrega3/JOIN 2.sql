--Enquetes e Criadores

SELECT
    e.id_enquete_pk,
    p.nome_perfil
FROM tabela_enquete e
INNER JOIN perfil p
ON e.id_perfil_criador_fk = p.id_perfil_pk;

--Consulta com filtro

SELECT *
FROM perfil
WHERE nome_perfil = 'Participante';

--Consulta com filtro de data

SELECT *
FROM tabela_usuario
WHERE data_nascimento > '1990-01-01';