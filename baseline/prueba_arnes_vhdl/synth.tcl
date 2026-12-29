# Generado por baseline/arnes_vhdl.py. Mismo part y reloj que L4 y que el
# baseline C++. Síntesis fuera de contexto: los puertos no se asignan a pines.
if {[catch {
  read_vhdl -vhdl2008 kernel.vhd
  read_xdc reloj.xdc
  synth_design -top fft_radix2 -part xcu280-fsvh2892-2L-e -mode out_of_context
  # Si por lo que sea la restricción no se aplicó, se crea aquí el reloj.
  if {[llength [get_clocks -quiet]] == 0} {
    create_clock -period 3.33 -name clk [get_ports clk]
  }
  puts "BASELINE_CLOCKS [llength [get_clocks -quiet]] [get_property PERIOD [get_clocks -quiet]]"
  report_utilization -file utilizacion.rpt
  report_timing_summary -file timing.rpt
  set ruta [get_timing_paths -quiet -max_paths 1 -nworst 1 -setup -sort_by slack]
  set wns NA
  if {[llength $ruta] > 0} {
    set s [get_property SLACK $ruta]
    if {$s ne ""} { set wns $s }
  }
  puts "BASELINE_WNS $wns"
} msg]} {
  puts "BASELINE_SYNTH_ERROR: $msg"
} else {
  puts "BASELINE_SYNTH_DONE"
}
exit
