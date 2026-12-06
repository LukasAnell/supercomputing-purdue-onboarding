#!/bin/bash
#SBATCH --job-name=pi_test
#SBATCH --account=<your_account>        # ask an officer
#SBATCH --partition=<partition_name>    # ask an officer
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --time=00:10:00
#SBATCH --output=pi_test_%j.out

module load gcc

export OMP_NUM_THREADS=$SLURM_CPUS_PER_TASK
export OMP_PROC_BIND=close
export OMP_PLACES=cores

./pi 1000000000 42
