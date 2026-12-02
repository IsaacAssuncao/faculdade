-- LIMPEZA TOTAL (Garante que o script rode limpo do zero, sem erros de duplicação)
DROP TABLE IF EXISTS visualizacao CASCADE;
DROP TABLE IF EXISTS tabela_voto CASCADE;
DROP TABLE IF EXISTS tabela_opcao CASCADE;
DROP TABLE IF EXISTS tabela_resultados CASCADE;
DROP TABLE IF EXISTS tabela_enquete CASCADE;
DROP TABLE IF EXISTS usuario_perfil CASCADE;
DROP TABLE IF EXISTS perfil CASCADE;
DROP TABLE IF EXISTS tabela_usuario CASCADE;

-- 1. Tabela de Usuários
CREATE TABLE tabela_usuario (
    cpf_pk VARCHAR(11) PRIMARY KEY,
    email VARCHAR(100) NOT NULL UNIQUE,
    data_nascimento DATE NOT NULL
);

-- 2. Tabela de Perfis
CREATE TABLE perfil (
    id_perfil_pk SERIAL PRIMARY KEY,
    nome_perfil VARCHAR(50) NOT NULL UNIQUE
);

-- 3. Tabela de Relacionamento (Usuário e Perfil)
CREATE TABLE usuario_perfil (
    cpf_fk VARCHAR(11),
    id_perfil_fk INT,
    CONSTRAINT pk_usuario_perfil PRIMARY KEY (cpf_fk, id_perfil_fk),
    CONSTRAINT fk_usuario FOREIGN KEY (cpf_fk) REFERENCES tabela_usuario(cpf_pk) ON DELETE CASCADE,
    CONSTRAINT fk_perfil FOREIGN KEY (id_perfil_fk) REFERENCES perfil(id_perfil_pk) ON DELETE CASCADE
);

-- 4. Tabela de Enquetes
CREATE TABLE tabela_enquete (
    id_enquete_pk SERIAL PRIMARY KEY,
    id_perfil_criador_fk INT,
    CONSTRAINT fk_perfil_criador FOREIGN KEY (id_perfil_criador_fk) 
        REFERENCES perfil(id_perfil_pk) 
        ON DELETE SET NULL
);

-- 5. Tabela de Resultados
CREATE TABLE tabela_resultados (
    id_resultado_pk SERIAL PRIMARY KEY,
    id_enquete_fk INT,
    descricao_resultado TEXT NOT NULL,
    CONSTRAINT fk_enquete_resultados FOREIGN KEY (id_enquete_fk) 
        REFERENCES tabela_enquete(id_enquete_pk) 
        ON DELETE CASCADE
);

-- 6. Tabela de Opções
CREATE TABLE tabela_opcao (
    id_opcao_pk SERIAL PRIMARY KEY,
    id_enquete_fk INT,
    descricao VARCHAR(255) NOT NULL,
    CONSTRAINT fk_enquete_opcao FOREIGN KEY (id_enquete_fk) 
        REFERENCES tabela_enquete(id_enquete_pk) 
        ON DELETE CASCADE
);

-- 7. Tabela de Votos
CREATE TABLE tabela_voto (
    id_voto_pk SERIAL PRIMARY KEY,
    id_perfil_fk INT,
    id_opcao_fk INT,
    CONSTRAINT fk_perfil_voto FOREIGN KEY (id_perfil_fk) REFERENCES perfil(id_perfil_pk) ON DELETE CASCADE,
    CONSTRAINT fk_opcao_voto FOREIGN KEY (id_opcao_fk) REFERENCES tabela_opcao(id_opcao_pk) ON DELETE CASCADE
);

-- 8. Tabela de Visualização (Nova!)
CREATE TABLE visualizacao (
    id_visualizacao_pk SERIAL PRIMARY KEY,
    id_perfil_fk INT,
    id_enquete_fk INT,
    CONSTRAINT fk_perfil_visualizacao FOREIGN KEY (id_perfil_fk) REFERENCES perfil(id_perfil_pk) ON DELETE CASCADE,
    CONSTRAINT fk_enquete_visualizacao FOREIGN KEY (id_enquete_fk) REFERENCES tabela_enquete(id_enquete_pk) ON DELETE CASCADE
);