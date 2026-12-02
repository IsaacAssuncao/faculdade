-- TESTE 1 - TRANSAÇÃO COM COMMIT
-- Objetivo: confirmar a gravação de uma nova enquete.

BEGIN;

INSERT INTO tabela_enquete (id_perfil_criador_fk)
VALUES (1);

COMMIT;

-- TESTE 2 - TRANSAÇÃO COM ROLLBACK
-- Objetivo: cancelar alterações realizadas durante
-- uma transação.

BEGIN;

INSERT INTO tabela_enquete (id_perfil_criador_fk)
VALUES (2);

ROLLBACK;


-- TESTE 3 - REGISTRO DE VOTO
-- Objetivo: registrar um voto válido em uma enquete,
-- respeitando as restrições de integridade referencial.

INSERT INTO tabela_voto
(id_perfil_fk, id_opcao_fk)
VALUES
(2,1);


-- TESTE 4 - CONSULTA DE CONSISTÊNCIA DOS DADOS
-- Objetivo: verificar a integridade dos relacionamentos
-- entre PERFIL, VOTO, OPÇÃO e ENQUETE.

SELECT
    p.nome_perfil,
    o.descricao AS opcao_escolhida,
    e.id_enquete_pk
FROM tabela_voto v
INNER JOIN perfil p
    ON v.id_perfil_fk = p.id_perfil_pk
INNER JOIN tabela_opcao o
    ON v.id_opcao_fk = o.id_opcao_pk
INNER JOIN tabela_enquete e
    ON o.id_enquete_fk = e.id_enquete_pk;