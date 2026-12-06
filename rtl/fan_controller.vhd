library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity fan_controller is
  generic (
    LOW_THRESHOLD  : natural range 0 to 255 := 20;
    HIGH_THRESHOLD : natural range 0 to 255 := 25
  );
  port (
    clk          : in std_logic;
    reset        : in std_logic;
    sample_valid : in std_logic;
    temperature  : in unsigned(7 downto 0);
    fan_on       : out std_logic
  );
end entity;

architecture learning_starter of fan_controller is
  signal state : std_logic := '0';
begin
  assert LOW_THRESHOLD < HIGH_THRESHOLD
    report "LOW_THRESHOLD must be less than HIGH_THRESHOLD"
    severity failure;

  fan_on <= state;

  process (clk)
  begin
    if rising_edge(clk) then
      if reset = '1' then
        state <= '0';
      elsif sample_valid = '1' then
        if temperature >= to_unsigned(HIGH_THRESHOLD, temperature'length) then
          state <= '1';
        elsif temperature <= to_unsigned(LOW_THRESHOLD, temperature'length) then
          state <= '0';
        end if;
      end if;
    end if;
  end process;
end architecture;
