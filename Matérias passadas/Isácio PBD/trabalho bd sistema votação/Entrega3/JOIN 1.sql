--Fazer as consultas Usuários e Perfis

SELECT
    u.cpf_pk,
    u.email,
    p.nome_perfil
FROM tabela_usuario u
INNER JOIN usuario_perfil up
    ON u.cpf_pk = up.cpf_fk
INNER JOIN perfil p
    ON up.id_perfil_fk = p.id_perfil_pk;