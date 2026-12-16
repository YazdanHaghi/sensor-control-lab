library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.env.all;

entity tb_fan_controller is
end entity;

architecture simulation of tb_fan_controller is
  signal clk : std_logic := '0';
  signal reset : std_logic := '0';
  signal sample_valid : std_logic := '0';
  signal temperature : unsigned(7 downto 0) := (others => '0');
  signal fan_on : std_logic;
begin
  clk <= not clk after 5 ns;
  dut : entity work.fan_controller
    port map (clk => clk, reset => reset, sample_valid => sample_valid,
              temperature => temperature, fan_on => fan_on);

  stimulus : process
    procedure step(temp : natural; valid : std_logic;
                   rst : std_logic; expected : std_logic) is
    begin
      temperature <= to_unsigned(temp, 8);
      sample_valid <= valid;
      reset <= rst;
      wait until rising_edge(clk);
      wait for 1 ns;
      assert fan_on = expected
        report "Unexpected fan state at sample " & integer'image(temp)
        severity error;
    end procedure;
  begin
    step(255, '1', '1', '0'); -- reset wins over an ON request
    step(24, '1', '0', '0');  -- deadband keeps OFF
    step(25, '1', '0', '1');  -- exact upper boundary
    step(23, '1', '0', '1');  -- deadband keeps ON
    step(20, '1', '0', '0');  -- exact lower boundary
    step(26, '1', '0', '1');
    step(0,  '0', '0', '1');  -- invalid sample holds state
    step(30, '1','1','0');
    step(0,  '1', '1', '0');
    report "All VHDL behavior checks passed" severity note;
    stop;
    wait;
  end process;
end architecture;
