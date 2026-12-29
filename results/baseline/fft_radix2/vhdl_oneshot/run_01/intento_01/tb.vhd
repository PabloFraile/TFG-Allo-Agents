-- Testbench generado por baseline/arnes_vhdl.py -- NO lo escribe el LLM.
-- Mismo vector de entrada que L2; la comparación con el golden model se hace
-- en Python con la misma tolerancia.
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.textio.all;

entity tb is
end entity;

architecture sim of tb is
  constant PERIODO   : time := 10 ns;   -- el periodo simulado no afecta a la latencia en ciclos
  constant N         : integer := 1024;
  constant MAX_CICLOS: integer := 5000000;
  signal clk      : std_logic := '0';
  signal rst      : std_logic := '1';
  signal in_we    : std_logic := '0';
  signal in_addr  : std_logic_vector(9 downto 0) := (others => '0');
  signal start    : std_logic := '0';
  signal done     : std_logic;
  signal out_addr : std_logic_vector(9 downto 0) := (others => '0');
  signal s_x_real : std_logic_vector(31 downto 0) := (others => '0');
  signal s_x_imag : std_logic_vector(31 downto 0) := (others => '0');
  signal s_y_real : std_logic_vector(31 downto 0) := (others => '0');
  signal s_y_imag : std_logic_vector(31 downto 0) := (others => '0');
  signal fin      : boolean := false;
begin
  clk <= not clk after PERIODO / 2 when not fin else clk;

  dut : entity work.fft_radix2
    port map (
      clk => clk,
      rst => rst,
      in_we => in_we,
      in_addr => in_addr,
      x_real => s_x_real,
      x_imag => s_x_imag,
      start => start,
      done => done,
      out_addr => out_addr,
      y_real => s_y_real,
      y_imag => s_y_imag
    );

  estimulo : process
    file f_in  : text open read_mode  is "vectores_in.txt";
    file f_out : text open write_mode is "salida.txt";
    variable l   : line;
    variable v   : std_logic_vector(31 downto 0);
    variable ciclos : integer := 0;
  begin
    -- reset síncrono
    rst <= '1';
    for k in 1 to 5 loop wait until rising_edge(clk); end loop;
    rst <= '0';
    wait until rising_edge(clk);

    -- carga de la entrada, una muestra por ciclo
    for i in 0 to N - 1 loop
      readline(f_in, l);
      hread(l, v); s_x_real <= v;
      hread(l, v); s_x_imag <= v;
      in_addr <= std_logic_vector(to_unsigned(i, in_addr'length));
      in_we   <= '1';
      wait until rising_edge(clk);
    end loop;
    in_we <= '0';
    wait until rising_edge(clk);

    -- start de un ciclo y medida de la latencia hasta done
    start <= '1';
    wait until rising_edge(clk);
    start <= '0';
    ciclos := 1;
    loop
      wait until rising_edge(clk);
      ciclos := ciclos + 1;
      exit when done = '1';
      if ciclos >= MAX_CICLOS then
        report "BASELINE_NO_DONE " & integer'image(ciclos) severity note;
        fin <= true;
        wait;
      end if;
    end loop;
    report "BASELINE_LAT " & integer'image(ciclos) severity note;

    -- lectura de la salida (latencia de lectura 1)
    for i in 0 to N - 1 loop
      out_addr <= std_logic_vector(to_unsigned(i, out_addr'length));
      wait until rising_edge(clk);
      wait for 1 ns;
      write(l, to_hstring(s_y_real));
      write(l, string'(" ")); write(l, to_hstring(s_y_imag));
      writeline(f_out, l);
    end loop;
    report "BASELINE_SIM_DONE" severity note;
    fin <= true;
    wait;
  end process;
end architecture;
