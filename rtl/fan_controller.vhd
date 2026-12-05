library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

entity fan_controller is
  generic (
    LOW_THRESHOLD : natural range 0 to 255 := 20;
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
  -- TODO: add a rising-edge clocked process.
  -- Synchronous reset has priority, then sample_valid, then hysteresis.
  -- Hold the state in the deadband and when sample_valid is '0'.
end architecture;
