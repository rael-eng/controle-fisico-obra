# Controle Fisico de Obra

Aplicacao de console em linguagem C para o trabalho avaliativo da disciplina **Bases de Programacao** da Universidade Veiga de Almeida.

## Integrante

| Nome completo | Matricula |
|---|---|
| Israel Ulrichsen Monteiro | 1260214369 |

## Descricao

O programa controla o avanco fisico de uma obra avaliada em 250 pontos divididos em 18 atividades. Permite registrar percentuais acumulados, calcular o Avanco Fisico Global, comparar realizado e previsto por data, gerar estatisticas e calcular pontos pelos criterios informados no trabalho.

Os dados da opcao 9 sao hipoteticos e destinam-se a demonstracao em sala.

## Compilar

Com GCC:

```bash
gcc -std=c11 -Wall -Wextra -pedantic controle_obra.c -o controle_obra -lm
```

No Windows:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic controle_obra.c -o controle_obra.exe -lm
```

Executar no Linux/macOS:

```bash
./controle_obra
```

Executar no Windows:

```powershell
.\controle_obra.exe
```

O arquivo tambem pode ser aberto no Code::Blocks, Dev-C++ ou OnlineGDB.

## Teste rapido

1. Escolha a opcao `9` para carregar os dados de demonstracao.
2. Escolha `4`; o AFG realizado deve ser aproximadamente `64.35%`.
3. Escolha `5`, mes `11` e dia `18`; o previsto sera `59.70%` e o resultado sera **ADIANTADA**.
4. Teste `abc` ou `99` no menu para verificar a validacao de entradas.

## Estrutura

- `controle_obra.c`: codigo-fonte principal.
- `README.md`: descricao e instrucoes.
- `pseudocodigo.txt`: algoritmos em Portugol.
- `quadro_recursos.txt`: recursos exigidos por funcao.
