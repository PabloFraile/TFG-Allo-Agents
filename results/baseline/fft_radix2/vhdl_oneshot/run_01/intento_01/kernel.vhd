library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use ieee.math_real.all;
use ieee.fixed_float_types.all;
use ieee.float_pkg.all;

entity fft_radix2 is
  port (
    clk      : in  std_logic;
    rst      : in  std_logic;
    in_we    : in  std_logic;
    in_addr  : in  std_logic_vector(9 downto 0);
    x_real   : in  std_logic_vector(31 downto 0);
    x_imag   : in  std_logic_vector(31 downto 0);
    start    : in  std_logic;
    done     : out std_logic;
    out_addr : in  std_logic_vector(9 downto 0);
    y_real   : out std_logic_vector(31 downto 0);
    y_imag   : out std_logic_vector(31 downto 0)
  );
end entity;

architecture rtl of fft_radix2 is

  constant N      : integer := 1024;
  constant HALFN  : integer := 512;

  type mem_array is array (0 to N-1) of std_logic_vector(31 downto 0);
  signal real_mem, imag_mem : mem_array := (others => (others => '0'));

  type tw_array is array (0 to HALFN-1) of std_logic_vector(31 downto 0);

  -- 10-bit bit-reversal, used to store the input already in bit-reversed
  -- order so that the iterative in-place DIT FFT below produces its
  -- output in natural order.
  function bitrev10(a : std_logic_vector(9 downto 0)) return integer is
    variable r : std_logic_vector(9 downto 0);
  begin
    for b in 0 to 9 loop
      r(b) := a(9 - b);
    end loop;
    return to_integer(unsigned(r));
  end function;

  -- Twiddle factor ROMs : TW_COS(k) = cos(2*pi*k/N), TW_SIN(k) = sin(2*pi*k/N)
  -- for k = 0 .. N/2-1. Evaluated at elaboration time (constant folding),
  -- no run-time trigonometric hardware is generated.
  function gen_tw_cos return tw_array is
    variable res : tw_array;
    variable ang : real;
  begin
    for k in 0 to HALFN-1 loop
      ang    := 2.0 * MATH_PI * real(k) / real(N);
      res(k) := to_slv(to_float(cos(ang), 8, 23));
    end loop;
    return res;
  end function;

  function gen_tw_sin return tw_array is
    variable res : tw_array;
    variable ang : real;
  begin
    for k in 0 to HALFN-1 loop
      ang    := 2.0 * MATH_PI * real(k) / real(N);
      res(k) := to_slv(to_float(sin(ang), 8, 23));
    end loop;
    return res;
  end function;

  constant TW_COS : tw_array := gen_tw_cos;
  constant TW_SIN : tw_array := gen_tw_sin;

  type state_t is (S_IDLE, S_CALC1, S_CALC2, S_WRITE, S_DONE);
  signal state : state_t := S_IDLE;

  signal stage_cnt : integer range 0 to 9       := 0;
  signal i_cnt     : integer range 0 to HALFN-1 := 0;
  signal half_v    : integer range 1 to HALFN   := 1;
  signal mfull_v   : integer range 2 to N       := 2;
  signal twstep_v  : integer range 1 to HALFN   := HALFN;

  signal idx1_r : integer range 0 to N-1 := 0;
  signal idx2_r : integer range 0 to N-1 := 0;

  signal op1_re_r, op1_im_r             : std_logic_vector(31 downto 0) := (others => '0');
  signal p_ct_r, p_si_r, p_ci_r, p_st_r  : std_logic_vector(31 downto 0) := (others => '0');
  signal res1_re_r, res1_im_r            : std_logic_vector(31 downto 0) := (others => '0');
  signal res2_re_r, res2_im_r            : std_logic_vector(31 downto 0) := (others => '0');

  signal done_reg : std_logic := '0';

begin

  done <= done_reg;

  -- Registered/combinational output read (combinational here, latency 1
  -- is also accepted by the protocol but not required)
  y_real <= real_mem(to_integer(unsigned(out_addr)));
  y_imag <= imag_mem(to_integer(unsigned(out_addr)));

  process(clk)
    variable idx1_v, idx2_v, tw_idx_v         : integer;
    variable u_re_v, u_im_v, t_re_v, t_im_v   : std_logic_vector(31 downto 0);
    variable cos_v, sin_v                     : std_logic_vector(31 downto 0);
    variable prod_re_v, prod_im_v             : std_logic_vector(31 downto 0);
  begin
    if rising_edge(clk) then
      if rst = '1' then
        state     <= S_IDLE;
        done_reg  <= '0';
        stage_cnt <= 0;
        i_cnt     <= 0;
        half_v    <= 1;
        mfull_v   <= 2;
        twstep_v  <= HALFN;
      else

        -- Sample loading : highest priority write port, used only while
        -- the testbench streams the N input samples (state = S_IDLE).
        -- Samples are stored directly at their bit-reversed address.
        if in_we = '1' then
          real_mem(bitrev10(in_addr)) <= x_real;
          imag_mem(bitrev10(in_addr)) <= x_imag;
        end if;

        case state is

          when S_IDLE =>
            if start = '1' then
              stage_cnt <= 0;
              i_cnt     <= 0;
              half_v    <= 1;
              mfull_v   <= 2;
              twstep_v  <= HALFN;
              done_reg  <= '0';
              state     <= S_CALC1;
            end if;

          when S_CALC1 =>
            -- Address generation for one butterfly of the current stage
            idx1_v   := (i_cnt / half_v) * mfull_v + (i_cnt mod half_v);
            idx2_v   := idx1_v + half_v;
            tw_idx_v := (i_cnt mod half_v) * twstep_v;

            u_re_v := real_mem(idx1_v);
            u_im_v := imag_mem(idx1_v);
            t_re_v := real_mem(idx2_v);
            t_im_v := imag_mem(idx2_v);
            cos_v  := TW_COS(tw_idx_v);
            sin_v  := TW_SIN(tw_idx_v);

            idx1_r   <= idx1_v;
            idx2_r   <= idx2_v;
            op1_re_r <= u_re_v;
            op1_im_r <= u_im_v;

            -- Partial products of the complex twiddle multiply
            p_ct_r <= to_slv(to_float(cos_v) * to_float(t_re_v));
            p_si_r <= to_slv(to_float(sin_v) * to_float(t_im_v));
            p_ci_r <= to_slv(to_float(cos_v) * to_float(t_im_v));
            p_st_r <= to_slv(to_float(sin_v) * to_float(t_re_v));

            state <= S_CALC2;

          when S_CALC2 =>
            -- Complex product : w*t = (cos*t_re+sin*t_im) + j(cos*t_im-sin*t_re)
            prod_re_v := to_slv(to_float(p_ct_r) + to_float(p_si_r));
            prod_im_v := to_slv(to_float(p_ci_r) - to_float(p_st_r));

            res1_re_r <= to_slv(to_float(op1_re_r) + to_float(prod_re_v));
            res1_im_r <= to_slv(to_float(op1_im_r) + to_float(prod_im_v));
            res2_re_r <= to_slv(to_float(op1_re_r) - to_float(prod_re_v));
            res2_im_r <= to_slv(to_float(op1_im_r) - to_float(prod_im_v));

            state <= S_WRITE;

          when S_WRITE =>
            real_mem(idx1_r) <= res1_re_r;
            imag_mem(idx1_r) <= res1_im_r;
            real_mem(idx2_r) <= res2_re_r;
            imag_mem(idx2_r) <= res2_im_r;

            if i_cnt = HALFN-1 then
              i_cnt <= 0;
              if stage_cnt = 9 then
                state    <= S_DONE;
                done_reg <= '1';
              else
                stage_cnt <= stage_cnt + 1;
                half_v    <= half_v * 2;
                mfull_v   <= mfull_v * 2;
                twstep_v  <= twstep_v / 2;
                state     <= S_CALC1;
              end if;
            else
              i_cnt <= i_cnt + 1;
              state <= S_CALC1;
            end if;

          when S_DONE =>
            if start = '1' then
              stage_cnt <= 0;
              i_cnt     <= 0;
              half_v    <= 1;
              mfull_v   <= 2;
              twstep_v  <= HALFN;
              done_reg  <= '0';
              state     <= S_CALC1;
            end if;

        end case;
      end if;
    end if;
  end process;

end architecture;
