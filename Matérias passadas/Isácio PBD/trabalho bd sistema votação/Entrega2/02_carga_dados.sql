-- ==========================================
-- INSERÇÃO DE DADOS (POPULANDO O BANCO)
-- ==========================================

-- 1. Inserindo Usuários de teste
INSERT INTO tabela_usuario (cpf_pk, email, data_nascimento) VALUES
('11122233344', 'ana.silva@email.com', '1995-05-15'),
('55566677788', 'carlos.souza@email.com', '1988-10-22'),
('99988877766', 'julia.lima@email.com', '2001-03-08');

-- 2. Inserindo Perfis de acesso
INSERT INTO perfil (nome_perfil) VALUES
('Administrador'),
('Organizador'),
('Participante');

-- 3. Vinculando Usuários aos seus Perfis (usuario_perfil)
-- (Aqui usamos os CPFs acima e os IDs gerados automaticamente: 1, 2 e 3)
INSERT INTO usuario_perfil (cpf_fk, id_perfil_fk) VALUES
('11122233344', 1), -- Ana é Administradora
('55566677788', 2), -- Carlos é Organizador
('99988877766', 3); -- Julia é Participante

-- 4. Criando Enquetes (tabela_enquete)
-- (id_perfil_criador_fk aponta para o perfil que criou, ex: 1 ou 2)
INSERT INTO tabela_enquete (id_perfil_criador_fk) VALUES
(1), -- Enquete criada pela Ana (Admin)
(2); -- Enquete criada pelo Carlos (Organizador)

-- 5. Criando as Opções para as Enquetes (tabela_opcao)
-- Enquete 1 (ID 1): Melhor dia para a reunião?
INSERT INTO tabela_opcao (id_enquete_fk, descricao) VALUES
(1, 'Segunda-feira'),
(1, 'Quarta-feira'),
(1, 'Sexta-feira');

-- Enquete 2 (ID 2): Qual tema do próximo evento?
INSERT INTO tabela_opcao (id_enquete_fk, descricao) VALUES
(2, 'Tecnologia e IA'),
(2, 'Design de Experiência');

-- 6. Simulando Visualizações (visualizacao)
INSERT INTO visualizacao (id_perfil_fk, id_enquete_fk) VALUES
(3, 1), -- Julia (Participante) visualizou a Enquete 1
(3, 2); -- Julia (Participante) visualizou a Enquete 2

-- 7. Simulando Votos (tabela_voto)
INSERT INTO tabela_voto (id_perfil_fk, id_opcao_fk) VALUES
(3, 2), -- Julia votou na opção 2 (Quarta-feira) da Enquete 1
(1, 4); -- Ana votou na opção 4 (Tecnologia e IA) da Enquete 2

-- 8. Registrando os Resultados consolidados (tabela_resultados)
INSERT INTO tabela_resultados (id_enquete_fk, descricao_resultado) VALUES
(1, 'A opção mais votada para a reunião foi Quarta-feira.'),
(2, 'O tema escolhido para o próximo evento foi Tecnologia e IA.');