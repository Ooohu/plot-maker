
## for one loop
#sed -n '2p' Message.txt > 2dplots_cicle.legend
#awk 'NR >= 4 && NR <= 19' Message.txt > 2dplots_cicle.dat
#gnuplot 2dplots_cicle.gp

for i in {1..9}; do
  sed -n "$(((i-1)*19+2))p" Message.txt > 2dplots_cicle.legend
  awk -v start=$((4 + (i-1)*19)) -v end=$((19 + (i-1)*19)) 'NR >= start && NR <= end' Message.txt > 2dplots_cicle.dat
  gnuplot 2dplots_cicle.gp
done
